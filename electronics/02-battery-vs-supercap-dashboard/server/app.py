import math
import os
import psycopg2
from flask import Flask, request, jsonify, send_from_directory

app = Flask(__name__)
DSN = os.environ["DATABASE_URL"]

def run(sql, args=(), fetch=False):
    conn = psycopg2.connect(DSN)
    try:
        with conn, conn.cursor() as cur:
            cur.execute(sql, args)
            return cur.fetchall() if fetch else None
    finally:
        conn.close()

run("create table if not exists readings(id serial primary key, ts timestamptz default now(), supercap real, battery real)")

@app.post("/api/data")
def add():
    d = request.get_json(silent=True) or {}
    try:
        values = (float(d["supercap"]), float(d["battery"]))
    except (KeyError, TypeError, ValueError, OverflowError):
        return jsonify(error="bad data"), 400
    if not all(math.isfinite(v) for v in values):
        return jsonify(error="bad data"), 400
    run("insert into readings(supercap,battery) values(%s,%s)", values)
    return jsonify(ok=True)

@app.get("/api/history")
def history():
    rows = run("select ts,supercap,battery from readings order by id desc limit 100", fetch=True)
    return jsonify([{"t": r[0].strftime("%H:%M:%S"), "supercap": r[1], "battery": r[2]} for r in rows[::-1]])

@app.get("/")
def home():
    return send_from_directory("static", "index.html")

app.run(host="0.0.0.0", port=5000)
