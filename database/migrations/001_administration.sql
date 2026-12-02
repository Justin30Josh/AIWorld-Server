-- AIWorld: additive administration migration. Back up live aiworld first.
-- Run with the game server stopped. Safe to run again; no player records are removed.
USE `aiworld`;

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
