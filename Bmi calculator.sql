CREATE DATABASE IF NOT EXISTS bmi_db;
USE bmi_db;
CREATE TABLE IF NOT EXISTS bmi_records (
    record_id INT AUTO_INCREMENT PRIMARY KEY,
    user_name VARCHAR(50) NOT NULL,
    age INT NOT NULL,
    gender VARCHAR(15) NOT NULL,
    weight_kg DECIMAL(5,2) NOT NULL,
    height_m DECIMAL(4,2) NOT NULL,
    bmi_value DECIMAL(5,2) NOT NULL,
    bmi_category VARCHAR(30) NOT NULL,
    weight_status VARCHAR(30) NOT NULL
);
SHOW TABLES;
SELECT * FROM bmi_records;