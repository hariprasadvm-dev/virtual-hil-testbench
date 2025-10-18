# # sim_containers/controller/app.py
# from flask import Flask, request, jsonify
# import requests, threading, time

# app = Flask(__name__)

# # ----------------------------
# # Global Parameters
# # ----------------------------
# Kp = 0.5      # proportional gain
# Ki = 0.05     # integral gain
# Kd = 0.1      # derivative gain
# desired_distance = 30.0  # meters

# integral = 0.0
# prev_error = 0.0
# running = False

# # Simulation timestep
# DT = 0.05  # 50 ms

# # Container URLs
# VEHICLE_URL = "http://vehicle_dynamics:5000"
# SENSOR_URL = "http://sensor_sim:6000"


# # ----------------------------
# # Control Logic
# # ----------------------------
# def control_step():
#     """Perform one control cycle: read sensor → compute PID → send actuator command."""
#     global integral, prev_error

#     try:
#         # 1. Get relative distance (sensor sim)
#         r = requests.get(f"{SENSOR_URL}/reading", timeout=1.0)
#         s = r.json()
#         rel_dist = s["rel_dist"]
#         rel_speed = s.get("rel_speed", 0.0)

#         # 2. Compute PID control
#         error = rel_dist - desired_distance
#         integral += error * DT
#         derivative = (error - prev_error) / DT
#         prev_error = error

#         # PID output: desired acceleration (m/s²)
#         u = Kp * error + Ki * integral + Kd * derivative

#         # 3. Convert control output to throttle/brake commands
#         if u >= 0:
#             throttle = min(u / 5.0, 1.0)
#             brake = 0.0
#         else:
#             throttle = 0.0
#             brake = min(-u / 5.0, 1.0)

#         # 4. Send commands to vehicle dynamics
#         payload = {"throttle": throttle, "brake": brake}
#         requests.post(f"{VEHICLE_URL}/set_actuators", json=payload, timeout=1.0)

#         print(f"[CTRL] rel_dist={rel_dist:.2f} err={error:.2f} u={u:.2f} thr={throttle:.2f} brk={brake:.2f}")

#     except Exception as e:
#         print(f"[CTRL] Error in control loop: {e}")


# def control_loop():
#     """Continuous background control loop."""
#     global running
#     while running:
#         control_step()
#         time.sleep(DT)


# # ----------------------------
# # API Endpoints
# # ----------------------------
# @app.route("/start", methods=["POST"])
# def start_controller():
#     global running
#     if not running:
#         running = True
#         threading.Thread(target=control_loop, daemon=True).start()
#         return jsonify({"status": "controller started"})
#     else:
#         return jsonify({"status": "already running"})


# @app.route("/stop", methods=["POST"])
# def stop_controller():
#     global running
#     running = False
#     return jsonify({"status": "controller stopped"})


# @app.route("/set_params", methods=["POST"])
# def set_params():
#     """Set PID and target distance parameters dynamically."""
#     global Kp, Ki, Kd, desired_distance
#     data = request.json
#     Kp = data.get("Kp", Kp)
#     Ki = data.get("Ki", Ki)
#     Kd = data.get("Kd", Kd)
#     desired_distance = data.get("desired_distance", desired_distance)
#     return jsonify({"Kp": Kp, "Ki": Ki, "Kd": Kd, "desired_distance": desired_distance})


# @app.route("/status", methods=["GET"])
# def status():
#     """Return current PID parameters."""
#     return jsonify({
#         "Kp": Kp, "Ki": Ki, "Kd": Kd,
#         "desired_distance": desired_distance,
#         "running": running
#     })


# # ----------------------------
# # Entry Point
# # ----------------------------
# if __name__ == "__main__":
#     app.run(host="0.0.0.0", port=7000)


#####


from flask import Flask, request, jsonify
import requests, threading, time

app = Flask(__name__)

# PID parameters
Kp, Ki, Kd = 0.5, 0.05, 0.1
desired_distance = 30.0

integral = 0.0
prev_error = 0.0
running = False
DT = 0.05

VEHICLE_URL = "http://vehicle_dynamics:5000"
SENSOR_URL  = "http://sensor_sim:6000"

def control_step():
    global integral, prev_error
    try:
        r = requests.get(f"{SENSOR_URL}/reading", timeout=1.0)
        s = r.json()
        rel_dist = s["rel_dist"]
        error = rel_dist - desired_distance
        integral += error * DT
        derivative = (error - prev_error) / DT
        prev_error = error
        u = Kp * error + Ki * integral + Kd * derivative

        if u >= 0:
            throttle, brake = min(u / 5.0, 1.0), 0.0
        else:
            throttle, brake = 0.0, min(-u / 5.0, 1.0)

        requests.post(f"{VEHICLE_URL}/set_actuators", json={"throttle": throttle, "brake": brake}, timeout=1.0)

        print(f"[CTRL] rel_dist={rel_dist:.2f} err={error:.2f} u={u:.2f} thr={throttle:.2f} brk={brake:.2f}")
    except Exception as e:
        print(f"[CTRL] Error: {e}")

def control_loop():
    global running
    while running:
        control_step()
        time.sleep(DT)

@app.route("/start", methods=["POST"])
def start_controller():
    global running
    if not running:
        running = True
        threading.Thread(target=control_loop, daemon=True).start()
        return jsonify({"status": "controller started"})
    return jsonify({"status": "already running"})

@app.route("/stop", methods=["POST"])
def stop_controller():
    global running
    running = False
    return jsonify({"status": "controller stopped"})

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=7000)
