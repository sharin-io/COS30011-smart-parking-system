<?php

/**
 * @file db_connect.php
 * @brief Database connection helper for Smart Parking IoT dashboard
 * @version 1.0.0
 * @date 2026-05-18
 * @author Shin Thant Thi Ri
 * @environment Apache2 Web Server, PHP 8.2+, MariaDB Driver
 * * @description Establishes a reusable MariaDB connection for dashboard pages.
 */

$host = 'localhost';
$user = 'sp_user';
$password = 'sp_password';
$database = 'smart_parking';

$mysqli = new mysqli($host, $user, $password, $database);
if ($mysqli->connect_errno) {
    die('Database connection failed: ' . $mysqli->connect_error);
}
