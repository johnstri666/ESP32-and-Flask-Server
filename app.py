
from flask import Flask, jsonify, render_template, request

app = Flask(__name__)

lampu_status = False


@app.route("/")
def index():

    return render_template("index.html", status=lampu_status)


@app.route("/status", methods=["GET"])
def get_status():

    return jsonify({"led": "on" if lampu_status else "off"})


@app.route("/toggle", methods=["POST"])
def toggle():
    global lampu_status

    data = request.get_json(silent=True) or {}
    action = data.get("action")

    if action == "on":
        lampu_status = True
    elif action == "off":
        lampu_status = False
    else:
        lampu_status = not lampu_status

    return jsonify({"led": "on" if lampu_status else "off"})


if __name__ == "__main__":
    # host="0.0.0.0" penting agar ESP32 (device lain di WiFi yang sama)
    # bisa mengakses server ini, bukan hanya localhost.
    app.run(host="0.0.0.0", port=5000, debug=True)