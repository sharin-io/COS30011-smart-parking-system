-- ============================================================================
-- @file schema.sql
-- @brief Relational Schema definitions for Smart Parking Management System
-- @version 1.1.0
-- @date 2026-05-16
-- @author Shin Thant Thi Ri
-- @target MariaDB Server 10.11+ / MySQL 8.0+
--
-- @description Establishes strict data integrity controls for transaction logs, live slot vector mapping, centralized system configuration registers, and autonomous logging tables to support the live PHP dashboard.
-- ============================================================================

CREATE DATABASE IF NOT EXISTS smart_parking;
USE smart_parking;

-- Table definitions (Users, Spots, Transactions, SystemDecisions, Settings)
