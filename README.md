# IoT Mini-Projects – Environmental Monitoring & Smart Garden Management

## Team Members

- Haddar Amani
- Bensouici Manel
- Habedine Anes Abdelmaoula

## Project Overview

This repository contains two IoT mini-projects developed using ESP32, Cisco Packet Tracer, Wokwi, AWS Cloud Services and Grafana.

The objective is to implement intelligent monitoring and automation systems through sensor data collection, secure cloud communication, automatic decision-making and data visualization.

## Group 3 – Environmental Monitoring

This project monitors indoor environmental conditions to improve comfort and safety.

### Features

- Temperature and humidity monitoring using DHT22.
- Smoke detection using an MQ-2 sensor.
- Automatic activation of an LED and buzzer.
- Email notifications through Amazon SNS.
- Historical data storage in Amazon DynamoDB.
- Near-real-time visualization using Grafana.

### Alert Conditions

- Temperature exceeds 35°C.
- Smoke sensor raw ADC value exceeds 2000.

### Architecture

Sensors → ESP32 → AWS IoT Core → AWS Lambda → CloudWatch → Grafana.

DynamoDB provides historical data storage, while Amazon SNS provides email notifications.

### MQTT Topic

`group3/environment`

## Group 4 – Smart Garden Management

This project implements an intelligent irrigation system based on soil moisture measurements.

### Features

- Soil moisture monitoring using a potentiometer as a simulated sensor.
- Automatic watering decisions using AWS Lambda.
- Bidirectional MQTT communication.
- Watering valve simulation using an LED.
- Historical data storage in DynamoDB.
- Soil moisture and valve status visualization using Grafana.

### Irrigation Conditions

- Soil moisture below 30%: valve OPEN.
- Soil moisture equal to or above 30%: valve CLOSED.

### Architecture

Soil moisture sensor → ESP32 → AWS IoT Core → AWS Lambda → MQTT command → ESP32 → Watering valve.

CloudWatch and Grafana provide monitoring and visualization.

### MQTT Telemetry Topic

`group4/garden/data`

## Technologies and Tools

| Technology | Purpose |
|---|---|
| Cisco Packet Tracer | IoT architecture and network simulation |
| Wokwi | Electronic circuit and ESP32 simulation |
| ESP32 | Sensor acquisition and actuator control |
| Arduino/C++ | Embedded programming |
| Python | AWS Lambda programming |
| MQTT | IoT communication |
| TLS | Secure communication |
| JSON | Data exchange format |
| AWS IoT Core | Device connectivity and message routing |
| AWS Lambda | Data processing and automation |
| Amazon DynamoDB | Historical data storage |
| Amazon SNS | Email notifications |
| Amazon CloudWatch | Custom metrics and monitoring |
| Grafana | Dashboard visualization |

## Repository Structure

- **Group3-EnvironmentalMonitoring/**
  - Wokwi source code and circuit configuration.
  - AWS Lambda source code.
  - Cisco Packet Tracer simulation.

- **Group4-SmartGarden/**
  - Wokwi source code and circuit configuration.
  - AWS Lambda source code.
  - Cisco Packet Tracer simulation.


## Challenges and Solutions

During implementation, several technical challenges were encountered:

- **Amazon Timestream restrictions:** AWS Academy Learner Lab restricted the required permissions. DynamoDB was used as an alternative storage solution, with CloudWatch providing time-series metrics.
- **MQTT command reception:** Communication between AWS Lambda and the ESP32 was tested and corrected to ensure automatic irrigation.
- **Asynchronous communication:** Temporary differences between sensor measurements and actuator states were identified during irrigation testing.

## Security

AWS private keys, confidential certificates and access credentials are intentionally excluded from this repository for security reasons.

Users must configure their own AWS credentials and device certificates before running the cloud-connected simulations.

## Conclusion

These projects demonstrate the integration of embedded systems, IoT communication protocols, cloud computing, automated decision-making and data visualization to develop intelligent environmental monitoring and irrigation solutions.

## Academic Project

Academic Year: 2026–2027

Developed as part of the IoT practical coursework.