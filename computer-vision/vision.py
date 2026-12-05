"""Reconstructed laptop vision bridge. Dry run unless --send is specified."""
import argparse, os, time, threading
from urllib.parse import urlparse

def choose(boxes, width):
    if not boxes or width <= 0: return False, 0
    x1,y1,x2,y2,confidence=max(boxes,key=lambda b:b[4])
    return True, max(-100,min(100,round(((x1+x2)/width-1)*100)))

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--camera',required=True); p.add_argument('--controller'); p.add_argument('--weights',required=True)
    p.add_argument('--classes',required=True,help='Comma-separated exact model class names'); p.add_argument('--confidence',type=float,default=.5); p.add_argument('--send',action='store_true'); p.add_argument('--device',default='cpu')
    a=p.parse_args(); token=os.getenv('AQUA_TOKEN','')
    if a.send and (not a.controller or not token or token=='CHANGE_ME'): p.error('Sending requires controller URL and AQUA_TOKEN')
    if not 0<a.confidence<=1: p.error('Invalid confidence')
    import cv2, requests
    from ultralytics import YOLO
    model=YOLO(a.weights); allowed={s.strip().lower() for s in a.classes.split(',') if s.strip()}
    if not allowed or not allowed.issubset({str(v).lower() for v in model.names.values()}): p.error('Classes must match model labels: '+str(model.names))
    lock=threading.Lock(); latest=[None,0]; quit_event=threading.Event()
    def capture():
        cap=cv2.VideoCapture(a.camera,cv2.CAP_FFMPEG)
        try:
            while not quit_event.is_set():
                ok,frame=cap.read()
                if not ok: break
                with lock: latest[:]=[frame,time.monotonic()]
        finally: cap.release()
    threading.Thread(target=capture,daemon=True).start()
    session=requests.Session(); last=0; started=time.monotonic(); active=False
    def send(seen,offset):
        r=session.post(a.controller.rstrip('/')+'/vision',params={'seen':int(seen),'offset':offset},headers={'X-Token':token},timeout=(.2,.25))
        if r.status_code==409: return False
        r.raise_for_status(); return True
    try:
        while True:
            with lock: frame,stamp=latest
            if frame is None or stamp==last:
                if time.monotonic()-(stamp or started)>2: break
                time.sleep(.02); continue
            last=stamp
            result=model.predict(frame,conf=a.confidence,device=a.device,verbose=False)[0]; boxes=[]
            for b in result.boxes:
                name=str(model.names[int(b.cls.item())]); confidence=float(b.conf.item())
                if name.lower() not in allowed: continue
                x1,y1,x2,y2=map(int,b.xyxy[0].tolist()); boxes.append((x1,y1,x2,y2,confidence)); cv2.rectangle(frame,(x1,y1),(x2,y2),(255,200,0),2); cv2.putText(frame,f'{name} {confidence:.2f}',(x1,max(15,y1-5)),0,.5,(255,200,0),1)
            seen,offset=choose(boxes,frame.shape[1]); fresh=time.monotonic()-stamp<.45
            if a.send:
                try: active=send(seen and fresh,offset if fresh else 0)
                except requests.RequestException as e: print('Control link:',e); break
            cv2.putText(frame,f'{"LIVE" if active else "PREVIEW / NOT AUTO"} target={seen and fresh} offset={offset}',(5,20),0,.5,(0,255,255),1)
            cv2.imshow('AquaPure vision',frame)
            if cv2.waitKey(1)&255==ord('q'): break
    finally:
        quit_event.set()
        if a.send:
            try: send(False,0)
            except requests.RequestException: pass
        session.close(); cv2.destroyAllWindows()
if __name__=='__main__': main()
