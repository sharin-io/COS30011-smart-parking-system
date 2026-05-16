#!/usr/bin/env python3
"""
@file config.py
@brief Edge layer configuration module for Smart Parking IoT
@version 1.0.0
@date 2026-05-17
@author Shin Thant Thi Ri
@environment Python 3.10+, Debian 12 Linux VM

@description Defines runtime configuration values and connection parameters for
             the edge processing engine.
"""

DATABASE_CONFIG = {
    "host": "localhost",
    "user": "sp_user",
    "password": "sp_password",
    "database": "smart_parking",
}

SERIAL_PORT = "/dev/ttyACM0"
SERIAL_BAUDRATE = 9600

API_CONFIG = {
    "weather_url": "https://api.weather.example/v1/current",
    "traffic_url": "https://api.traffic.example/v1/status",
}
