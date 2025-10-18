# 🚗 Virtual HiL Testbench for Adaptive Cruise Control (ACC)

### 🧠 Overview
This project implements a **Virtual Hardware-in-the-Loop (HiL) Testbench** for testing an **Adaptive Cruise Control (ACC)** system in a simulated environment.  
It provides a modular and containerized framework that emulates the real-world interaction between:
- Vehicle dynamics,
- Sensors, and
- The control algorithm (controller).

A **Qt-based GUI** allows users to visualize live vehicle states, tune PID controller parameters, and interact with the simulation in real time.

---

## Technologies
- Python, Flask (for backend services)
- C++17, Qt6 (for GUI)
- Docker & Docker Compose
- REST API communication

---

## 🏗️ System Architecture

### 📦 Core Components
The project follows a **service-oriented architecture**, where each subsystem runs in its own **Docker container**.

| Module | Description | Port | Tech Stack |
|--------|--------------|------|-------------|
| **Vehicle Dynamics** | Simulates longitudinal motion of the ego vehicle. Responds to throttle/brake commands and updates vehicle state. | `5000` | Python (Flask) |
| **Sensor Simulation** | Simulates radar or LiDAR sensors by calculating relative distance and adding measurement noise. | `6000` | Python (Flask) |
| **Controller** | Implements the ACC logic (PID-based control). Adjusts throttle and brake based on desired distance and current sensor input. | `7000` | Python (Flask) |
| **Qt GUI** | User interface to visualize data, start/stop simulation, and tune PID parameters. | — | C++17 / Qt6 |

---

## Project Directory Structure

    virtual-hil-testbench/
    │
    ├── sim_containers/
    │   ├── vehicle_dynamics/
    │   │   ├── app.py
    │   │   ├── requirements.txt
    │   │   └── Dockerfile
    │   │
    │   ├── sensor_sim/
    │   │   ├── app.py
    │   │   ├── requirements.txt
    │   │   └── Dockerfile
    │   │
    │   └── controller/
    │       ├── app.py
    │       ├── requirements.txt
    │       └── Dockerfile
    │
    ├── qt_gui/
    │   ├── src/
    │   │   ├── main.cpp
    │   │   ├── MainWindow.cpp
    │   │   ├── MainWindow.h
    │   │   └── MainWindow.ui
    │   ├── CMakeLists.txt
    │   └── build/
    │
    ├── docker-compose.yml
    └── README.md

---

## 🔁 Data Flow Between Modules


                    ┌──────────────────────┐
                    │      GUI (Qt)        │
                    │----------------------│
                    │ - Start/Stop sim     │
                    │ - Adjust PID params  │
                    │ - Display telemetry  │
                    └────────┬─────────────┘
                             │ REST (HTTP)
                             ▼
                    ┌──────────────────────┐
                    │     Controller       │
                    │----------------------│
                    │ PID control logic    │
                    │ → sends throttle/brk │
                    │ ← gets sensor data   │
                    └────────┬─────────────┘
                             │ REST (HTTP)
                             ▼
                ┌──────────────────────────────┐
                │   Vehicle Dynamics Model     │
                │------------------------------│
                │ Simulates ego vehicle motion │
                │ Publishes vehicle state      │
                └────────┬──────────────┬──────┘
                         │              │
                    REST (HTTP)     REST (HTTP)
                         │              │
                         ▼              ▼
                ┌────────────────┐   ┌────────────────┐
                │  Sensor Sim    │   │  Controller    │
                │----------------│   │ Receives dist  │
                │ Adds noise, etc│   │ Computes cmd   │
                └────────────────┘   └────────────────┘

---

## ⚙️ Communication Protocol

Each container exposes a **REST API** using **Flask**.  
The Qt GUI communicates with these backends using **HTTP requests** via `QNetworkAccessManager`.

#### Example Endpoints

| Service | Endpoint | Method | Description |
|----------|-----------|--------|--------------|
| Vehicle Dynamics | `/state` | `GET` | Returns current vehicle state (speed, position, accel) |
| Vehicle Dynamics | `/reset` | `POST` | Resets vehicle state to default |
| Sensor Sim | `/measure` | `GET` | Returns relative distance measurement (with noise) |
| Controller | `/start` | `POST` | Starts control loop |
| Controller | `/stop` | `POST` | Stops control loop |
| Controller | `/set_params` | `POST` | Updates PID coefficients and desired distance |

---

#### Example Response (Vehicle `/state`)
```json
{
  "velocity": 15.2,
  "position": 23.8,
  "acceleration": 0.2,
  "throttle": 0.56,
  "brake": 0.0
}
```
---

## How to Run
```bash
# Build and start containers
docker compose up --build


# Run the GUI
cd qt_gui/build
./virtual_hil_gui
```
---

## Example GUI
<img width="746" height="381" alt="image" src="https://github.com/user-attachments/assets/05de06b8-cf97-4f19-8bd4-c9045a3d0d4c" />


---

## 🔮 Future Improvements

| Category      | Idea                                          | Benefit                           |
| ------------- | --------------------------------------------- | --------------------------------- |
| Communication | Replace REST with ROS 2 or ZeroMQ             | Real-time performance             |
| Simulation    | Add lateral dynamics (steering, lane keeping) | Closer to full ADAS               |
| Controller    | Implement MPC or fuzzy logic                  | Improved control performance      |
| Visualization | Add live plots or 3D visualization            | More intuitive feedback           |
| Testing       | Integrate CI/CD and unit tests                | Professional-grade reliability    |
| Real Hardware | Interface with CAN / dSPACE                   | True Hardware-in-the-Loop testing |
