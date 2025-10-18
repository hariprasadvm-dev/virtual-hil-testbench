# # sim_containers/sensor_sim/app.py
# from flask import Flask, jsonify
# import requests, threading, time, random

# app = Flask(__name__)

# # ----------------------------
# # Simulated lead vehicle state
# # ----------------------------
# lead_pos = 100.0    # meters ahead initially
# lead_vel = 25.0     # m/s (~90 km/h)
# ego_pos = 0.0
# ego_vel = 0.0
# rel_dist = lead_pos - ego_pos
# rel_speed = lead_vel - ego_vel

# VEHICLE_URL = "http://vehicle_dynamics:5000"
# DT = 0.05
# running = True


# def update_sensor():
#     """Continuously update relative distance and speed."""
#     global lead_pos, lead_vel, ego_pos, ego_vel, rel_dist, rel_speed

#     while running:
#         try:
#             # Get ego vehicle state
#             r = requests.get(f"{VEHICLE_URL}/state", timeout=1.0)
#             v = r.json()
#             ego_pos = v["position"]
#             ego_vel = v["velocity"]

#             # Update lead vehicle (random slowdowns)
#             lead_accel = random.uniform(-0.5, 0.5)
#             lead_vel = max(0.0, lead_vel + lead_accel * DT)
#             lead_pos += lead_vel * DT

#             # Compute relative metrics
#             rel_dist = max(0.0, lead_pos - ego_pos)
#             rel_speed = lead_vel - ego_vel

#         except Exception as e:
#             print(f"[SENSOR] Error: {e}")

#         time.sleep(DT)


# threading.Thread(target=update_sensor, daemon=True).start()


# @app.route("/reading", methods=["GET"])
# def get_reading():
#     """Return current relative distance and speed."""
#     return jsonify({
#         "rel_dist": rel_dist,
#         "rel_speed": rel_speed,
#         "lead_vel": lead_vel,
#         "lead_pos": lead_pos,
#         "ego_vel": ego_vel,
#         "ego_pos": ego_pos
#     })


# if __name__ == "__main__":
#     app.run(host="0.0.0.0", port=6000)

######

from flask import Flask, jsonify
import requests, threading, time, random

app = Flask(__name__)

# Lead vehicle state
lead_pos = 100.0    # meters ahead initially
lead_vel = 25.0     # m/s
ego_pos = 0.0
ego_vel = 0.0
rel_dist = lead_pos - ego_pos
rel_speed = lead_vel - ego_vel

VEHICLE_URL = "http://vehicle_dynamics:5000"
DT = 0.05
running = True

def update_sensor():
    """Continuously update relative distance and speed."""
    global lead_pos, lead_vel, ego_pos, ego_vel, rel_dist, rel_speed
    while running:
        try:
            r = requests.get(f"{VEHICLE_URL}/state", timeout=1.0)
            v = r.json()
            ego_pos = v["position"]
            ego_vel = v["velocity"]

            # Lead vehicle dynamics (random slowdowns/accelerations)
            lead_accel = random.uniform(-0.5, 0.5)
            lead_vel = max(0.0, lead_vel + lead_accel * DT)
            lead_pos += lead_vel * DT

            # Compute relative distance/speed
            rel_dist = max(0.0, lead_pos - ego_pos)
            rel_speed = lead_vel - ego_vel

        except Exception as e:
            print(f"[SENSOR] Error: {e}")

        time.sleep(DT)

threading.Thread(target=update_sensor, daemon=True).start()

@app.route("/reading", methods=["GET"])
def get_reading():
    """Return relative distance and speed for controller."""
    return jsonify({
        "rel_dist": rel_dist,
        "rel_speed": rel_speed,
        "lead_vel": lead_vel,
        "lead_pos": lead_pos,
        "ego_vel": ego_vel,
        "ego_pos": ego_pos
    })

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=6000)
