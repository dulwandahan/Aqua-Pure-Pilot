# Laptop vision bridge (2026 reconstruction)

Use Python 3.10 or 3.11 in a virtual environment. Install `pip install -r requirements.txt`. Supply your own compatible Ultralytics YOLO weights and exact waste class labels. Original weights and training data are unavailable. Generic COCO weights can demonstrate bottle detection, not reliable floating-trash recognition. No weights are bundled.

Preview only (no motor commands):

```powershell
python vision.py --camera http://192.168.1.20/stream --weights yolov8n.pt --classes bottle
```

After bench validation, set `$env:AQUA_TOKEN = 'your-configured-token'` and add `--controller http://192.168.1.21 --send`. Replace example IPs. Select automatic mode on the ESP32 dashboard; the bridge never arms the controller. Press q to exit. The bridge sends the Stage 2 `/vision` POST with `seen` and normalized `offset` (-100 left, +100 right). Stale inference sends no target; the controller independently expires its 750 ms lease. Slow inference may disarm the robot. Use `--device 0` only with a working CUDA PyTorch installation. Keep the network isolated; HTTP tokens are not encrypted.

Target selection is highest confidence among allowed classes; it is not tracking, path planning or distance estimation. Test with motors disconnected first. Camera buffering can introduce additional latency not measured by the local frame timestamp. No aquatic deployment until physical validation.
