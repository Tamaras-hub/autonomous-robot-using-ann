# autonomous-robot-using-ann

An autonomous mobile robot developed using an Artificial Neural Network (ANN) to make movement decisions and avoid obstacles based on ultrasonic sensor measurements.

The project combines neural network training in Python with embedded implementation on an Arduino UNO, allowing the robot to perform real-time inference and control its motors autonomously.

## Project Overview

The robot uses two HC-SR04 ultrasonic sensors to detect obstacles on its left and right sides. Their distance measurements are normalized and processed by a previously trained Artificial Neural Network.

The ANN determines the robot's movement direction based on the sensor inputs, allowing it to advance, turn left, turn right, or move backward.

Unlike conventional rule-based obstacle avoidance systems, this project uses a trained neural network to generate movement decisions.

<p align="center">
  <img src="documentacion/1000213498.jpg" width="500" alt="Autonomous robot">
</p>

## System Architecture

The development process is divided into two main stages:

### 1. Artificial Neural Network Training

The ANN was implemented and trained from scratch in Python using NumPy.

The training process includes:
- Dataset definition with different obstacle configurations.
- Neural network initialization.
- Forward propagation.
- Backpropagation.
- Weight optimization.
- Mean Squared Error (MSE) monitoring.
- Testing with unseen input samples and boundary cases.

### 2. Embedded Implementation

After training, the resulting weights were transferred to the Arduino UNO firmware.

The microcontroller performs the following operations:
1. Reads the left and right ultrasonic sensors.
2. Normalizes the measured distances.
3. Executes forward propagation using the trained weights.
4. Interprets the neural network outputs.
5. Controls the motors according to the predicted movement.

## Neural Network Architecture

The implemented network has a `[2, 3, 2]` architecture:

| Layer | Neurons | Description |
|---|---:|---|
| Input layer | 2 | Normalized left and right sensor distances |
| Hidden layer | 3 | Processes input information |
| Output layer | 2 | Generates movement-related outputs |

**Activation function:** Hyperbolic tangent (`tanh`).

**Training algorithm:** Backpropagation.

**Learning rate:** 0.03.

**Training epochs:** 15,001.

**Dataset size:** 77 samples.

### Input Features

| Input | Description |
|---|---|
| X1 | Normalized distance measured by the left ultrasonic sensor |
| X2 | Normalized distance measured by the right ultrasonic sensor |

Distance normalization:

- 0.0 represents a very close obstacle.
- 1.0 represents the maximum detection distance (60 cm).

### Output Features

The network generates two outputs:

| Output | Meaning |
|---|---|
| Giro | Turning direction |
| Dirección | Forward or backward movement |

The target output patterns used during training are:

| Movement | Giro | Dirección |
|---|---:|---:|
| Move forward | 0 | 1 |
| Turn right | 1 | 1 |
| Turn left | -1 | 1 |
| Move backward | 0 | -1 |

The Arduino firmware interprets these outputs using predefined thresholds.

## Hardware Components

| Component | Description |
|---|---|
| Arduino UNO | Main microcontroller |
| 2 × HC-SR04 | Ultrasonic distance sensors |
| L298N | Dual H-bridge motor driver |
| DC motors | Robot movement |
| Robot chassis | Mobile platform |
| Battery | Power supply |

## Pin Configuration

### Ultrasonic Sensors

| Sensor | Arduino Pin |
|---|---|
| Left TRIG | 7 |
| Left ECHO | 6 |
| Right TRIG | 11 |
| Right ECHO | 12 |

### L298N Motor Driver

| Signal | Arduino Pin |
|---|---|
| IN1 | 2 |
| IN2 | 3 |
| IN3 | 4 |
| IN4 | 5 |
| ENA | 9 |
| ENB | 10 |

## Repository Structure

```text
carrito-autonomo-ann/
│
├── entrenamiento/
│   └── entrenamiento_ANN.ipynb
│
├── firmware/
│   └── ann_motores.ino
│
├── documentation/
│   └── videos/
│
├── README.md
└── .gitignore
```

## Installation and Setup

### 1. Clone the repository

```bash
git clone https://github.com/YOUR-USERNAME/carrito-autonomo-ann.git
cd carrito-autonomo-ann
```

### 2. Run the ANN training notebook

Install the required Python libraries:

```bash
pip install numpy matplotlib jupyter
```

Open the notebook:

```bash
jupyter notebook
```

Run `entrenamiento/entrenamiento_ANN.ipynb` to reproduce the neural network training process and obtain the trained weights.

### 3. Upload the firmware to Arduino UNO

1. Open `firmware/ann_motores.ino` in the Arduino IDE.
2. Connect the Arduino UNO.
3. Select Arduino UNO as the board.
4. Select the appropriate COM port.
5. Upload the firmware.

Make sure the sensors and motor driver are connected according to the pin configuration.

## Decision-Making Process

The robot uses the ANN outputs to select one of four movement actions:

- **Forward:** when no turning or backward condition is detected.
- **Turn right:** when the turning output exceeds the positive threshold.
- **Turn left:** when the turning output exceeds the negative threshold.
- **Backward:** when the direction output falls below its threshold.

The firmware also includes motor speed configuration and movement timing.

## Demonstration

Videos demonstrating the robot's operation will be added to this section.

https://www.instagram.com/reel/DgOflMai3Qx/ 

## Technologies Used

- Python
- NumPy
- Matplotlib
- Artificial Neural Networks
- Backpropagation
- Arduino UNO
- Embedded C++
- HC-SR04 Ultrasonic Sensors
- L298N Motor Driver

## Future Improvements

- Expand the training dataset with more obstacle configurations.
- Evaluate model performance using quantitative metrics.
- Test the robot under different environmental conditions.
- Improve sensor reliability and movement response.
- Explore more complex neural network architectures.

## Author

**Tamara Valeria Escobar Andrade**

Mechatronics Engineering Student

Interested in robotics, artificial intelligence, automation, and embedded systems.

---

*Academic project developed as part of Mechatronics Engineering studies.*
