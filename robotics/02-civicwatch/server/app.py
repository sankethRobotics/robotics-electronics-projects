import os, sqlite3, time, uuid
from flask import Flask, request, redirect
from markupsafe import escape

app = Flask(__name__)
app.config["MAX_CONTENT_LENGTH"] = 5 * 1024 * 1024
KEY = os.environ["ADMIN_KEY"]
os.makedirs("uploads", exist_ok=True)
state = {"run": "STOP", "vac": "VAC0", "robot": {}, "seen": 0.0}

def db():
    c = sqlite3.connect("reports.db")
    c.execute("create table if not exists reports(id integer primary key, area text, details text, email text, photo text)")
    return c

@app.post("/api/robot")
def robot():
    now = time.monotonic()
    if now - state["seen"] > 2:
        state["run"], state["vac"] = "STOP", "VAC0"
    state["seen"] = now
    state["robot"] = request.get_json(silent=True) or {}
    return state["run"] + "," + state["vac"]

@app.get("/")
def form():
    return """<h2>Report garbage</h2><form method=post action=/report enctype=multipart/form-data>
    Area <input name=area required><br>Details <input name=details><br>Email <input type=email name=email required><br>
    Photo <input type=file name=photo accept=image/* required><br><button>Send</button></form>"""

@app.post("/report")
def report():
    f = request.files["photo"]
    ext = os.path.splitext(f.filename)[1].lower()
    if ext not in (".jpg", ".jpeg", ".png"):
        return "JPG or PNG only", 400
    name = uuid.uuid4().hex + ext
    f.save(os.path.join("uploads", name))
    with db() as c:
        c.execute("insert into reports(area,details,email,photo) values(?,?,?,?)",
                  (request.form["area"], request.form.get("details", ""), request.form["email"], name))
    return redirect("/")

@app.route("/admin", methods=["GET", "POST"])
def admin():
    auth = request.authorization
    if not auth or auth.password != KEY:
        return "Login required", 401, {"WWW-Authenticate": "Basic"}
    if request.method == "POST":
        a = request.form["action"]
        online = time.monotonic() - state["seen"] <= 2
        if a == "STOP" or (a == "START" and online):
            state["run"] = a
        if a in ("VAC0", "VAC1"):
            state["vac"] = a
        return redirect("/admin")
    with db() as c:
        rows = c.execute("select id,area,details,email from reports order by id desc").fetchall()
    buttons = "".join(f"<button name=action value={a}>{a}</button>" for a in ("START", "STOP", "VAC1", "VAC0"))
    items = "".join(f"<li>{escape(' | '.join(map(str, r)))}</li>" for r in rows)
    return f"<form method=post>{buttons}</form><p>{escape(str(state['robot']))}</p><ul>{items}</ul>"

app.run(host="0.0.0.0", port=5000)
