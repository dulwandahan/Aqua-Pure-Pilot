from pathlib import Path
import re, subprocess, tempfile
root = Path(__file__).resolve().parents[1]
html = (root/'web-interface/dashboard.html').read_text().strip()
sketch = (root/'firmware/main-controller/main-controller.ino').read_text()
embedded = re.search(r'R"HTML\((.*?)\)HTML"', sketch, re.S).group(1).strip()
assert html == embedded, 'Dashboard copies differ'
with tempfile.TemporaryDirectory() as d:
    p = Path(d)/'dashboard.js'
    p.write_text(re.search(r'<script>(.*?)</script>', html, re.S).group(1))
    subprocess.run(['node','--check',str(p)],check=True)
print('Dashboard parity and JavaScript syntax passed')
