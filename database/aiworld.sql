-- Fresh empty database only. Existing installations: use upgrade_existing.sql.
CREATE DATABASE IF NOT EXISTS `aiworld` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE `aiworld`;
SET NAMES utf8mb4;

CREATE TABLE `accounts` (
    `id` INT NOT NULL AUTO_INCREMENT PRIMARY KEY,
    `username` VARCHAR(24) NOT NULL,
    `password_hash` VARCHAR(255) NOT NULL,
    `admin_level` TINYINT UNSIGNED NOT NULL DEFAULT 0,
    `created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    `last_login` DATETIME DEFAULT NULL,
    UNIQUE KEY `username` (`username`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE `characters` (
    `id` INT NOT NULL AUTO_INCREMENT PRIMARY KEY,
    `account_id` INT NOT NULL,
    `character_name` VARCHAR(24) NOT NULL,
    `gender` ENUM('Male','Female') NOT NULL,
    `age` TINYINT UNSIGNED NOT NULL,
    `skin` INT NOT NULL DEFAULT 0,
    `cash` INT NOT NULL DEFAULT 5000,
    `health` FLOAT NOT NULL DEFAULT 100,
    `armor` FLOAT NOT NULL DEFAULT 0,
    `position_x` FLOAT NOT NULL DEFAULT 2495,
    `position_y` FLOAT NOT NULL DEFAULT -1687,
    `position_z` FLOAT NOT NULL DEFAULT 13.5,
    `facing_angle` FLOAT NOT NULL DEFAULT 0,
    `interior` INT NOT NULL DEFAULT 0,
    `virtual_world` INT NOT NULL DEFAULT 0,
    `created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    UNIQUE KEY `character_name` (`character_name`),
    KEY `account_id` (`account_id`),
    CONSTRAINT `characters_ibfk_1` FOREIGN KEY (`account_id`) REFERENCES `accounts` (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `account_registration_attempts` (
    `id` BIGINT UNSIGNED NOT NULL AUTO_INCREMENT PRIMARY KEY,
    `ip_address` VARCHAR(45) CHARACTER SET ascii COLLATE ascii_bin NOT NULL,
    `attempted_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    KEY `idx_registration_ip_time` (`ip_address`, `attempted_at`),
    KEY `idx_registration_time` (`attempted_at`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;


CREATE TABLE IF NOT EXISTS `account_login_attempts` (
    `id` BIGINT UNSIGNED NOT NULL AUTO_INCREMENT PRIMARY KEY,
    `account_id` INT NOT NULL,
    `ip_address` VARCHAR(45) CHARACTER SET ascii COLLATE ascii_bin NOT NULL,
    `attempted_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    KEY `idx_login_account_time` (`account_id`, `attempted_at`),
    KEY `idx_login_ip_time` (`ip_address`, `attempted_at`),
    KEY `idx_login_time` (`attempted_at`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `account_bans` (
    `account_id` INT NOT NULL PRIMARY KEY,
    `banned_by` INT NOT NULL,
    `reason` VARCHAR(100) NOT NULL,
    `banned_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT `account_bans_ibfk_1` FOREIGN KEY (`account_id`) REFERENCES `accounts` (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `admin_actions` (
    `id` BIGINT UNSIGNED NOT NULL AUTO_INCREMENT PRIMARY KEY,
    `actor_account_id` INT NOT NULL,
    `target_account_id` INT DEFAULT NULL,
    `action` VARCHAR(24) NOT NULL,
    `reason` VARCHAR(100) NOT NULL,
    `created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    KEY `idx_admin_actor_action_time` (`actor_account_id`, `action`, `created_at`),
    KEY `idx_admin_target_time` (`target_account_id`, `created_at`),
    KEY `idx_admin_action_time` (`action`, `created_at`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
