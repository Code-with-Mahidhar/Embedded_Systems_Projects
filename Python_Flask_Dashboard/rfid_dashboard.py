from flask import Flask, request, jsonify, render_template_string
import sqlite3
from pathlib import Path
from datetime import datetime

APP_DIR = Path(__file__).resolve().parent
DB_PATH = APP_DIR / "rfid_scans.db"

app = Flask(__name__)

DASHBOARD_HTML = r"""
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>RFID Monitoring Dashboard</title>
<style>
:root { color-scheme: dark; --bg:#0b1220; --panel:#121d30; --line:#26364f;
        --muted:#9aabc2; --text:#edf4ff; --blue:#4da3ff; --green:#35c98a; }
* { box-sizing:border-box; }
body { margin:0; font-family:Arial,Helvetica,sans-serif; background:var(--bg); color:var(--text); }
.wrap { max-width:1150px; margin:0 auto; padding:28px 18px 50px; }
header { display:flex; align-items:center; justify-content:space-between; gap:16px; flex-wrap:wrap; margin-bottom:24px; }
h1 { margin:0; font-size:clamp(23px,4vw,32px); }
.sub { color:var(--muted); margin-top:7px; font-size:14px; }
.status { border:1px solid #23664e; background:#123728; color:#8cf0bd; padding:8px 12px; border-radius:20px; font-size:13px; }
.cards { display:grid; grid-template-columns:repeat(3,minmax(0,1fr)); gap:14px; margin-bottom:18px; }
.panel,.stat { background:var(--panel); border:1px solid var(--line); border-radius:15px; }
.stat { padding:19px; }
.stat .label { color:var(--muted); font-size:13px; }
.stat .value { font-size:30px; font-weight:700; margin-top:9px; }
.panel { padding:20px; margin-top:16px; }
.panel h2 { font-size:17px; margin:0 0 16px; }
.latest-grid { display:grid; grid-template-columns:1.5fr 1fr 1fr; gap:12px; }
.latest-cell { background:#0d1728; border:1px solid var(--line); padding:14px; border-radius:10px; min-width:0; }
.k { color:var(--muted); font-size:11px; text-transform:uppercase; letter-spacing:.08em; }
.v { margin-top:8px; font-size:15px; overflow-wrap:anywhere; }
.uid { color:#8fc5ff; font-weight:700; font-size:21px; letter-spacing:.04em; }
.controls { display:flex; gap:10px; flex-wrap:wrap; margin-bottom:14px; }
input { background:#0d1728; border:1px solid var(--line); color:var(--text); padding:11px 12px; border-radius:9px; min-width:220px; flex:1; }
button { background:#1e6fc2; color:white; border:0; border-radius:9px; padding:10px 14px; cursor:pointer; }
button.secondary { background:#26364f; }
.table-wrap { overflow-x:auto; }
table { width:100%; border-collapse:collapse; min-width:650px; }
th,td { text-align:left; padding:12px 10px; border-bottom:1px solid var(--line); font-size:13px; }
th { color:var(--muted); font-weight:600; }
.pill { color:#8cf0bd; background:#123728; padding:5px 9px; border-radius:20px; font-size:12px; }
.empty { color:var(--muted); text-align:center; padding:28px; }
.footer { color:var(--muted); font-size:12px; margin-top:16px; }
@media(max-width:700px) {
 .cards { grid-template-columns:1fr; }
 .latest-grid { grid-template-columns:1fr; }
 .wrap { padding:20px 12px 35px; }
}
</style>
</head>
<body>
<div class="wrap">
<header>
  <div>
    <h1>RFID Monitoring System</h1>
    <div class="sub">ESP32 DevKit V1 · RC522 · Live scan history</div>
  </div>
  <div class="status" id="connection">● Dashboard connected</div>
</header>

<section class="cards">
  <div class="stat"><div class="label">TOTAL SCANS</div><div class="value" id="total">0</div></div>
  <div class="stat"><div class="label">UNIQUE CARDS</div><div class="value" id="unique">0</div></div>
  <div class="stat"><div class="label">LATEST SCAN</div><div class="value" id="lastScan" style="font-size:17px">Waiting...</div></div>
</section>

<section class="panel">
  <h2>Latest RFID Scan</h2>
  <div class="latest-grid">
    <div class="latest-cell"><div class="k">Card UID</div><div class="v uid" id="latestUid">Waiting for a card...</div></div>
    <div class="latest-cell"><div class="k">Card type</div><div class="v" id="latestType">—</div></div>
    <div class="latest-cell"><div class="k">Scanned at</div><div class="v" id="latestTime">—</div></div>
  </div>
</section>

<section class="panel">
  <h2>Permanent Scan History</h2>
  <div class="controls">
    <input id="search" type="search" placeholder="Search by RFID UID or card type">
    <button class="secondary" onclick="loadData()">Refresh</button>
    <button onclick="downloadCSV()">Export CSV</button>
  </div>
  <div class="table-wrap">
    <table>
      <thead><tr><th>#</th><th>Card UID</th><th>Card type</th><th>UID size</th><th>Device</th><th>Scan time</th></tr></thead>
      <tbody id="rows"><tr><td colspan="6" class="empty">Waiting for scans...</td></tr></tbody>
    </table>
  </div>
  <div class="footer">Scan records are stored in rfid_scans.db on this PC. Dashboard refreshes automatically every 1.5 seconds.</div>
</section>
</div>

<script>
let allScans = [];

function safeText(value) {
  return String(value ?? "");
}
function renderRows() {
  const q = document.getElementById("search").value.trim().toLowerCase();
  const filtered = allScans.filter(s =>
    safeText(s.uid).toLowerCase().includes(q) ||
    safeText(s.card_type).toLowerCase().includes(q)
  );
  const tbody = document.getElementById("rows");
  if (!filtered.length) {
    tbody.innerHTML = '<tr><td colspan="6" class="empty">No matching scans found.</td></tr>';
    return;
  }
  tbody.innerHTML = filtered.map(s => `
    <tr>
      <td>${s.id}</td>
      <td><strong>${safeText(s.uid)}</strong></td>
      <td>${safeText(s.card_type)}</td>
      <td>${s.uid_size} bytes</td>
      <td>${safeText(s.device)}</td>
      <td>${safeText(s.scanned_at)}</td>
    </tr>`).join("");
}
async function loadData() {
  try {
    const [scansResponse, statsResponse] = await Promise.all([
      fetch("/api/scans?limit=500"),
      fetch("/api/stats")
    ]);
    if (!scansResponse.ok || !statsResponse.ok) throw new Error("API error");
    allScans = await scansResponse.json();
    const stats = await statsResponse.json();
    document.getElementById("total").textContent = stats.total_scans;
    document.getElementById("unique").textContent = stats.unique_cards;
    document.getElementById("connection").textContent = "● Dashboard connected";
    document.getElementById("connection").style.color = "#8cf0bd";
    if (allScans.length) {
      const latest = allScans[0];
      document.getElementById("lastScan").textContent = latest.scanned_at;
      document.getElementById("latestUid").textContent = latest.uid;
      document.getElementById("latestType").textContent = latest.card_type;
      document.getElementById("latestTime").textContent = latest.scanned_at;
    }
    renderRows();
  } catch (e) {
    document.getElementById("connection").textContent = "● Server unavailable";
    document.getElementById("connection").style.color = "#ff9c9c";
  }
}
function downloadCSV() {
  const header = ["id","uid","card_type","uid_size","device","scanned_at"];
  const quote = v => '"' + String(v ?? "").replaceAll('"','""') + '"';
  const lines = [header.join(",")];
  allScans.slice().reverse().forEach(s => lines.push(header.map(k => quote(s[k])).join(",")));
  const blob = new Blob([lines.join("\\r\\n")], {type:"text/csv;charset=utf-8"});
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url; a.download = "rfid_scan_history.csv"; a.click();
  URL.revokeObjectURL(url);
}
document.getElementById("search").addEventListener("input", renderRows);
loadData();
setInterval(loadData, 1500);
</script>
</body>
</html>
"""

def get_db():
    conn = sqlite3.connect(DB_PATH)
    conn.row_factory = sqlite3.Row
    return conn

def initialize_database():
    with get_db() as conn:
        conn.execute("""
            CREATE TABLE IF NOT EXISTS scans (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                uid TEXT NOT NULL,
                card_type TEXT NOT NULL,
                uid_size INTEGER NOT NULL,
                device TEXT NOT NULL,
                scanned_at TEXT NOT NULL
            )
        """)
        conn.execute("CREATE INDEX IF NOT EXISTS idx_scans_uid ON scans(uid)")

@app.get("/")
def dashboard():
    return render_template_string(DASHBOARD_HTML)

@app.get("/health")
def health():
    return jsonify({"status": "ok", "service": "RFID dashboard"})

@app.post("/api/scan")
def receive_scan():
    data = request.get_json(silent=True)
    if not isinstance(data, dict):
        return jsonify({"error": "Expected JSON request body"}), 400

    uid = str(data.get("uid", "")).strip().upper()
    card_type = str(data.get("card_type", "Unknown")).strip()
    device = str(data.get("device", "ESP32")).strip()
    uid_size = data.get("uid_size")

    # Accept only colon-separated hexadecimal UID bytes.
    parts = uid.split(":")
    if not uid or not all(len(p) == 2 and all(c in "0123456789ABCDEF" for c in p) for p in parts):
        return jsonify({"error": "Invalid RFID UID"}), 400
    if len(parts) > 10:
        return jsonify({"error": "UID is too long"}), 400
    try:
        uid_size = int(uid_size)
    except (TypeError, ValueError):
        return jsonify({"error": "uid_size must be an integer"}), 400
    if uid_size != len(parts):
        return jsonify({"error": "uid_size does not match UID"}), 400

    scanned_at = datetime.now().astimezone().isoformat(timespec="seconds")

    with get_db() as conn:
        cursor = conn.execute(
            "INSERT INTO scans (uid, card_type, uid_size, device, scanned_at) VALUES (?, ?, ?, ?, ?)",
            (uid, card_type[:80], uid_size, device[:80], scanned_at)
        )
        scan_id = cursor.lastrowid

    print(f"[RFID] {uid} | {card_type} | {scanned_at}")
    return jsonify({"status": "saved", "id": scan_id, "uid": uid, "scanned_at": scanned_at}), 201

@app.get("/api/scans")
def get_scans():
    try:
        limit = int(request.args.get("limit", 200))
    except ValueError:
        limit = 200
    limit = max(1, min(limit, 1000))

    with get_db() as conn:
        rows = conn.execute(
            "SELECT id, uid, card_type, uid_size, device, scanned_at FROM scans ORDER BY id DESC LIMIT ?",
            (limit,)
        ).fetchall()
    return jsonify([dict(row) for row in rows])

@app.get("/api/stats")
def get_stats():
    with get_db() as conn:
        total = conn.execute("SELECT COUNT(*) FROM scans").fetchone()[0]
        unique = conn.execute("SELECT COUNT(DISTINCT uid) FROM scans").fetchone()[0]
        latest = conn.execute("SELECT scanned_at FROM scans ORDER BY id DESC LIMIT 1").fetchone()
    return jsonify({
        "total_scans": total,
        "unique_cards": unique,
        "latest_scan": latest[0] if latest else None
    })

if __name__ == "__main__":
    initialize_database()
    print("RFID dashboard starting...")
    print("Open on this PC: http://localhost:5000")
    print("Database file:", DB_PATH)
    # 0.0.0.0 allows ESP32 on the same LAN to reach this PC.
    app.run(host="0.0.0.0", port=5000, debug=False)
