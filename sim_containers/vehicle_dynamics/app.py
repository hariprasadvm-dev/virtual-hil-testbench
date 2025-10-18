# # sim_containers/vehicle_dynamics/app.py
# from flask import Flask, request, jsonify
# import threading, time

# app = Flask(__name__)

# # ----------------------------
# # Vehicle state variables
# # ----------------------------
# velocity = 0.0    # m/s
# position = 0.0    # m
# acceleration = 0.0
# throttle = 0.0
# brake = 0.0

# running = True
# DT = 0.05  # 50 ms

# # ----------------------------
# # Physics Model
# # ----------------------------
# def update_vehicle():
#     """Simple longitudinal vehicle dynamics model."""
#     global velocity, position, acceleration, throttle, brake
#     mass = 1200.0  # kg
#     max_force = 4000.0  # N (approx 0.33g accel)

#     while running:
#         # Compute net acceleration
#         drive_force = throttle * max_force
#         brake_force = brake * max_force * 2.0
#         resist = 0.3 * velocity  # simple drag term
#         accel = (drive_force - brake_force - resist) / mass

#         # Integrate dynamics
#         velocity += accel * DT
#         if velocity < 0:
#             velocity = 0
#         position += velocity * DT
#         acceleration = accel

#         time.sleep(DT)

# # Start dynamics thread
# threading.Thread(target=update_vehicle, daemon=True).start()

# # ----------------------------
# # API Endpoints
# # ----------------------------
# @app.route("/set_actuators", methods=["POST"])
# def set_actuators():
#     """Receive throttle and brake commands from the controller."""
#     global throttle, brake
#     data = request.json
#     throttle = float(data.get("throttle", 0.0))
#     brake = float(data.get("brake", 0.0))
#     return jsonify({"throttle": throttle, "brake": brake})


# @app.route("/state", methods=["GET"])
# def get_state():
#     """Return current vehicle state."""
#     return jsonify({
#         "velocity": velocity,
#         "position": position,
#         "acceleration": acceleration,
#         "throttle": throttle,
#         "brake": brake
#     })


# @app.route("/reset", methods=["POST"])
# def reset():
#     """Reset vehicle to initial conditions."""
#     global velocity, position
#     velocity = 0.0
#     position = 0.0
#     return jsonify({"status": "reset"})


# if __name__ == "__main__":
#     app.run(host="0.0.0.0", port=5000)

#####


from flask import Flask, request, jsonify
import threading, time

app = Flask(__name__)

# Vehicle state
velocity = 0.0
position = 0.0
acceleration = 0.0
throttle = 0.0
brake = 0.0

running = True
DT = 0.05

def update_vehicle():
    global velocity, position, acceleration, throttle, brake
    mass = 1200.0
    max_force = 4000.0

    while running:
        # Apply small default throttle for GUI demo
        applied_throttle = throttle if throttle > 0 else 0.3
        drive_force = applied_throttle * max_force
        brake_force = brake * max_force * 2.0
        resist = 0.3 * velocity
        accel = (drive_force - brake_force - resist) / mass

        velocity += accel * DT
        if velocity < 0: velocity = 0
        position += velocity * DT
        acceleration = accel

        time.sleep(DT)

threading.Thread(target=update_vehicle, daemon=True).start()

@app.route("/set_actuators", methods=["POST"])
def set_actuators():
    global throttle, brake
    data = request.json
    throttle = float(data.get("throttle", 0.0))
    brake = float(data.get("brake", 0.0))
    return jsonify({"throttle": throttle, "brake": brake})

@app.route("/state", methods=["GET"])
def get_state():
    return jsonify({
        "velocity": velocity,
        "position": position,
        "acceleration": acceleration,
        "throttle": throttle,
        "brake": brake
    })

@app.route("/reset", methods=["POST"])
def reset():
    global velocity, position
    velocity = 0.0
    position = 0.0
    return jsonify({"status": "reset"})

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)
