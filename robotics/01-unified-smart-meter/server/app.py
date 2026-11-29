import math
from flask import Flask, request, jsonify

app = Flask(__name__)
readings = []
TARIFF_PER_KWH = 8.0
TARIFF_PER_LITRE = 0.05

def finite_number(value):
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        return False
    try:
        return math.isfinite(value)
    except OverflowError:
        return False

@app.post("/api/readings")
def add():
    data = request.get_json(silent=True)
    if not isinstance(data, dict):
        return jsonify(error="bad json"), 400
    if not all(finite_number(data.get(k)) and data[k] >= 0 for k in ("wh", "litres")):
        return jsonify(error="wh and litres must be finite numbers, zero or more"), 400
    readings.append({k: v for k, v in data.items() if finite_number(v)})
    del readings[:-1000]
    return jsonify(ok=True)

@app.get("/")
def latest():
    if not readings:
        return jsonify(message="no data yet")
    r = readings[-1]
    bill = r["wh"] / 1000 * TARIFF_PER_KWH + r["litres"] * TARIFF_PER_LITRE
    return jsonify(latest=r, estimated_bill=round(bill, 4))

app.run(host="0.0.0.0", port=5000)
