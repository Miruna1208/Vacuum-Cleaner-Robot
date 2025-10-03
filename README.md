# Vacuum BEE – Autonomous Cleaning Robot

**Vacuum BEE** is a compact and efficient autonomous vacuum cleaner robot designed to simplify household cleaning. Built with Arduino and IR sensors, the robot can navigate through a room, avoid obstacles, and perform cleaning tasks using a fan-based suction system.  

## Features
- **Autonomous navigation** with infrared sensors for obstacle detection and avoidance  
- **Efficient cleaning** on multiple surfaces (parquet, tile, carpet)  
- **Compact design (21x21 cm)** for reaching tight spaces and corners  
- **Long battery life** with a 2600 mAh Li-Ion battery (up to 200 minutes of operation)  
- **Eco-friendly** design with optimized energy consumption  
- **Stable mobility** using two main wheels and a ball-caster  

## Components
- Arduino UNO development board  
- 2 DC motors + dual H-Bridge motor driver (L298)  
- Fan module controlled by MOSFET IRF520  
- 2 IR sensors for obstacle detection  
- 2 wheels + 1 ball-caster  
- Voltage step-down module (12V → 5V)  
- Li-Ion battery pack (2 cells)  
- Connectors, wires, chassis  

## How It Works
- The robot moves forward by default.  
- If the **left sensor detects an obstacle**, the robot turns right.  
- If the **right sensor detects an obstacle**, the robot turns left.  
- If **both sensors detect obstacles**, the robot moves back and executes a turn sequence to escape corners.  
- If **no obstacles are detected**, it continues moving forward.  

## Team Contributions
- **Enache Vlad-Rareș** – Project idea, code optimization, component selection, documentation  
- **Stănescu Miruna-Ioana** – Code implementation, circuit design, component selection, documentation  
- **Gomoi Andreea-Cătălina** – Hardware implementation, circuit design, documentation  

## Demo
🎥 Project demonstration video (hardware in action):  
👉 [WhatsApp Video Demo](media/WhatsApp%20Video%202025-10-03%20at%2012.56.02_1375227c.mp4)

*(You can replace the path above with the real video file path if you upload it to the repo, e.g., `assets/demo.mp4` or via GitHub Releases.)*  

## Future Improvements
- Integration of advanced sensors (ultrasonic or LiDAR) for better mapping  
- Smarter path planning algorithms for full-room coverage  
- Remote control or app integration for scheduling and monitoring  

---

🚀 *Vacuum BEE is an academic project developed at the Faculty of Automatic Control and Computers, UNSTPB (2024).*  
