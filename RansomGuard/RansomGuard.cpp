// ===============================================
// RANSOMGUARD Linux - No SQLite Dependency
// ===============================================
// Author: Security Researcher
// License: MIT (Open Source)
// Platform: Linux
// Dependencies: None (built-in logging)
// ===============================================

#include <iostream>
#include <cmath>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <thread>
#include <atomic>
#include <chrono>
#include <mutex>
#include <queue>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>
#include <unistd.h>
#include <dirent.h>
#include <signal.h>
#include <fcntl.h>
#include <limits.h>
#include <sstream>
#include <iomanip>
#include <ctime>

namespace fs = std::filesystem;

// ==================== CONFIGURATION ====================
struct Config {
    // Monitoring
    std::vector<std::string> protectedPaths = {
        "/home",
        "/etc",
        "/var/www",
        "/opt"
    };
    
    std::vector<std::string> criticalExtensions = {
        ".doc", ".docx", ".pdf", ".xls", ".xlsx",
        ".ppt", ".pptx", ".jpg", ".png", ".txt",
        ".sql", ".db", ".cpp", ".h", ".py", ".java",
        ".conf", ".config", ".yml", ".yaml", ".json"
    };
    
    // Detection thresholds
    int maxFileRenamesPerMinute = 50;
    int maxEncryptionAttempts = 10;
    double entropyThreshold = 7.5; // High entropy = encrypted
    
    // Backup settings
    std::string backupPath = "/var/backups/RansomGuard";
    std::string logPath = "/var/log/RansomGuard";
    std::string quarantinePath = "/var/lib/RansomGuard/quarantine";
    int backupIntervalMinutes = 60;
    int maxBackupVersions = 10;
    
    // Response actions
    bool autoQuarantine = true;
    bool autoBlockProcess = true;
    bool alertUser = true;
};

// ==================== LOGGING SYSTEM ====================
class Logger {
private:
    std::string logFile;
    std::mutex logMutex;
    
public:
    Logger(const std::string& path = "/var/log/RansomGuard/ransomguard.log") {
        logFile = path;
        fs::create_directories(fs::path(logFile).parent_path());
        
        // Create initial log entry
        log("INFO", "SYSTEM", "Logger initialized");
    }
    
    void log(const std::string& type, const std::string& source, 
             const std::string& message, int severity = 1) {
        std::lock_guard<std::mutex> lock(logMutex);
        
        auto now = std::chrono::system_clock::now();
        auto now_time = std::chrono::system_clock::to_time_t(now);
        char timestamp[100];
        std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", std::localtime(&now_time));
        
        std::string severityStr;
        std::string emoji;
        switch(severity) {
            case 1: severityStr = "INFO"; emoji = "ℹ️"; break;
            case 2: severityStr = "LOW"; emoji = "⚠️"; break;
            case 3: severityStr = "MEDIUM"; emoji = "🚨"; break;
            case 4: severityStr = "HIGH"; emoji = "🔥"; break;
            case 5: severityStr = "CRITICAL"; emoji = "💀"; break;
            default: severityStr = "UNKNOWN"; emoji = "❓";
        }
        
        std::string logEntry = std::string(timestamp) + " [" + severityStr + "] " + 
                              emoji + " [" + source + "] " + message;
        
        // Write to file
        std::ofstream file(logFile, std::ios::app);
        if (file.is_open()) {
            file << logEntry << std::endl;
            file.close();
        }
        
        // Also print to console (for severity >= 3)
        if (severity >= 3) {
            std::cout << logEntry << std::endl;
        }
    }
    
    std::vector<std::string> getRecentLogs(int count = 50) {
        std::lock_guard<std::mutex> lock(logMutex);
        std::vector<std::string> logs;
        
        std::ifstream file(logFile);
        if (file.is_open()) {
            std::string line;
            while (std::getline(file, line)) {
                logs.push_back(line);
            }
            file.close();
        }
        
        // Return only the most recent logs
        if (logs.size() > count) {
            logs.erase(logs.begin(), logs.end() - count);
        }
        
        return logs;
    }
};

// ==================== LINUX UTILITIES ====================
class LinuxUtils {
public:
    static std::string getCurrentUser() {
        struct passwd *pw = getpwuid(getuid());
        return pw ? std::string(pw->pw_name) : "unknown";
    }
    
    static std::string getHomeDirectory() {
        const char* home = getenv("HOME");
        return home ? std::string(home) : "/home/" + getCurrentUser();
    }
    
    static bool isRoot() {
        return geteuid() == 0;
    }
    
    static std::string executeCommand(const std::string& cmd) {
        std::string result;
        char buffer[128];
        FILE* pipe = popen(cmd.c_str(), "r");
        if (!pipe) return "";
        
        while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
            result += buffer;
        }
        pclose(pipe);
        return result;
    }
    
    static std::vector<std::string> getRunningProcesses() {
        std::vector<std::string> processes;
        DIR* dir = opendir("/proc");
        if (!dir) return processes;
        
        struct dirent* entry;
        while ((entry = readdir(dir)) != NULL) {
            if (entry->d_type == DT_DIR) {
                char* endptr;
                long pid = strtol(entry->d_name, &endptr, 10);
                if (*endptr == '\0') {
                    std::string cmdline = "/proc/" + std::string(entry->d_name) + "/cmdline";
                    std::ifstream file(cmdline);
                    if (file.is_open()) {
                        std::string line;
                        if (std::getline(file, line)) {
                            processes.push_back(line);
                        }
                    }
                }
            }
        }
        closedir(dir);
        return processes;
    }
    
    static bool killProcess(int pid) {
        return kill(pid, SIGKILL) == 0;
    }
    
    static bool createDirectory(const std::string& path) {
        return mkdir(path.c_str(), 0755) == 0;
    }
    
    static std::string getFileOwner(const std::string& path) {
        struct stat statbuf;
        if (stat(path.c_str(), &statbuf) == 0) {
            struct passwd* pw = getpwuid(statbuf.st_uid);
            return pw ? std::string(pw->pw_name) : "unknown";
        }
        return "unknown";
    }
    
    static std::string calculateSHA256(const std::string& filePath) {
        // Simple file hash calculation (for demonstration)
        // In production, use OpenSSL or similar
        std::ifstream file(filePath, std::ios::binary);
        if (!file) return "";
        
        // Simple XOR hash (not cryptographic, just for demo)
        unsigned int hash = 0;
        char ch;
        while (file.get(ch)) {
            hash = (hash << 5) ^ (hash >> 27) ^ static_cast<unsigned char>(ch);
        }
        
        std::stringstream ss;
        ss << std::hex << std::setw(8) << std::setfill('0') << hash;
        return ss.str();
    }
    
    static double calculateEntropy(const std::string& filePath) {
        std::ifstream file(filePath, std::ios::binary);
        if (!file) return 0.0;
        
        long long byteCounts[256] = {0};
        long long totalBytes = 0;
        char byte;
        
        while (file.get(byte)) {
            byteCounts[(unsigned char)byte]++;
            totalBytes++;
        }
        
        if (totalBytes == 0) return 0.0;
        
        double entropy = 0.0;
        for (int i = 0; i < 256; i++) {
            if (byteCounts[i] > 0) {
                double probability = (double)byteCounts[i] / totalBytes;
                entropy -= probability * log2(probability);
            }
        }
        
        return entropy;
    }
};

// ==================== FILE MONITOR ====================
class FileMonitor {
private:
    Config& config;
    Logger& logger;
    std::atomic<bool> running{true};
    std::thread monitorThread;
    std::unordered_map<std::string, std::string> fileHashes;
    std::mutex hashMutex;
    
public:
    FileMonitor(Config& cfg, Logger& log) : config(cfg), logger(log) {}
    
    ~FileMonitor() {
        stop();
    }
    
    void start() {
        monitorThread = std::thread([this]() { monitorLoop(); });
        logger.log("INFO", "FileMonitor", "File monitoring started");
    }
    
    void stop() {
        running = false;
        if (monitorThread.joinable()) {
            monitorThread.join();
        }
        logger.log("INFO", "FileMonitor", "File monitoring stopped");
    }
    
    void scanDirectory(const std::string& path) {
        try {
            for (const auto& entry : fs::recursive_directory_iterator(path)) {
                if (!running) return;
                
                if (entry.is_regular_file()) {
                    checkFile(entry.path().string());
                }
            }
        } catch (const std::exception& e) {
            logger.log("ERROR", "FileMonitor", 
                      std::string("Error scanning ") + path + ": " + e.what(), 2);
        }
    }
    
private:
    void monitorLoop() {
        logger.log("INFO", "FileMonitor", "Starting continuous monitoring");
        
        while (running) {
            // Periodically scan all protected directories
            for (const auto& path : config.protectedPaths) {
                if (fs::exists(path)) {
                    scanDirectory(path);
                }
            }
            
            // Sleep before next scan
            std::this_thread::sleep_for(std::chrono::seconds(10));
        }
    }
    
    void checkFile(const std::string& filePath) {
        if (!isCriticalFile(filePath)) {
            return;
        }
        
        try {
            std::string currentHash = LinuxUtils::calculateSHA256(filePath);
            
            std::lock_guard<std::mutex> lock(hashMutex);
            auto it = fileHashes.find(filePath);
            
            if (it != fileHashes.end()) {
                // Hash changed - check for encryption
                if (it->second != currentHash) {
                    double entropy = LinuxUtils::calculateEntropy(filePath);
                    
                    if (entropy > config.entropyThreshold) {
                        logger.log("CRITICAL", "FileMonitor", 
                                  "Possible encryption detected: " + filePath + 
                                  " (entropy: " + std::to_string(entropy) + ")", 5);
                        
                        if (config.autoQuarantine) {
                            quarantineFile(filePath);
                        }
                    }
                    
                    fileHashes[filePath] = currentHash;
                }
            } else {
                // First time seeing this file
                fileHashes[filePath] = currentHash;
                logger.log("INFO", "FileMonitor", 
                          "New file registered: " + filePath + 
                          " (hash: " + currentHash + ")", 1);
            }
            
            // Check for suspicious extensions
            if (hasSuspiciousExtension(filePath)) {
                logger.log("HIGH", "FileMonitor", 
                          "Suspicious file extension: " + filePath, 4);
            }
            
        } catch (const std::exception& e) {
            // File might be in use or permissions issue
        }
    }
    
    bool isCriticalFile(const std::string& filePath) {
        std::string ext = fs::path(filePath).extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        
        for (const auto& criticalExt : config.criticalExtensions) {
            if (ext == criticalExt) {
                return true;
            }
        }
        return false;
    }
    
    bool hasSuspiciousExtension(const std::string& filePath) {
        std::string ext = fs::path(filePath).extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        
        std::vector<std::string> suspiciousExtensions = {
            ".encrypted", ".locked", ".crypt", ".ransom",
            ".exe", ".vbs", ".js", ".bat"
        };
        
        for (const auto& susExt : suspiciousExtensions) {
            if (ext == susExt) {
                return true;
            }
        }
        return false;
    }
    
    void quarantineFile(const std::string& filePath) {
        fs::create_directories(config.quarantinePath);
        
        std::string fileName = fs::path(filePath).filename().string();
        std::string quarantineFile = config.quarantinePath + "/" + fileName + "." + 
                                   std::to_string(std::time(nullptr));
        
        try {
            fs::copy(filePath, quarantineFile, fs::copy_options::overwrite_existing);
            fs::remove(filePath);
            
            logger.log("HIGH", "FileMonitor", 
                      "File quarantined: " + filePath + " -> " + quarantineFile, 4);
            
            // Log quarantine action
            std::ofstream quarantineLog(config.quarantinePath + "/quarantine.log", std::ios::app);
            if (quarantineLog.is_open()) {
                auto now = std::time(nullptr);
                quarantineLog << std::ctime(&now) << " " << filePath << " -> " << quarantineFile << std::endl;
                quarantineLog.close();
            }
            
        } catch (const std::exception& e) {
            logger.log("ERROR", "FileMonitor", 
                      "Failed to quarantine " + filePath + ": " + e.what(), 3);
        }
    }
};

// ==================== PROCESS MONITOR ====================
class ProcessMonitor {
private:
    Config& config;
    Logger& logger;
    std::atomic<bool> running{true};
    std::thread monitorThread;
    std::unordered_map<std::string, int> processOperationCount;
    std::mutex processMutex;
    
public:
    ProcessMonitor(Config& cfg, Logger& log) : config(cfg), logger(log) {}
    
    ~ProcessMonitor() {
        stop();
    }
    
    void start() {
        monitorThread = std::thread([this]() { monitorLoop(); });
        logger.log("INFO", "ProcessMonitor", "Process monitoring started");
    }
    
    void stop() {
        running = false;
        if (monitorThread.joinable()) {
            monitorThread.join();
        }
        logger.log("INFO", "ProcessMonitor", "Process monitoring stopped");
    }
    
private:
    void monitorLoop() {
        while (running) {
            checkRunningProcesses();
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }
    
    void checkRunningProcesses() {
        auto processes = LinuxUtils::getRunningProcesses();
        
        for (const auto& process : processes) {
            if (isSuspiciousProcess(process)) {
                logger.log("HIGH", "ProcessMonitor", 
                          "Suspicious process detected: " + process, 4);
                
                if (config.autoBlockProcess) {
                    blockProcess(process);
                }
            }
            
            // Check for rapid file operations
            checkProcessBehavior(process);
        }
    }
    
    bool isSuspiciousProcess(const std::string& process) {
        if (process.empty()) return false;
        
        std::string lowerProcess = process;
        std::transform(lowerProcess.begin(), lowerProcess.end(), lowerProcess.begin(), ::tolower);
        
        std::vector<std::string> suspiciousPatterns = {
            "crypt", "lock", "ransom", "encrypt", "decrypt",
            "wannacry", "locky", "cerber", "petya",
            "miner", "cryptominer", "bitcoin", "monero",
            "keylogger", "trojan", "backdoor", "rootkit"
        };
        
        for (const auto& pattern : suspiciousPatterns) {
            if (lowerProcess.find(pattern) != std::string::npos) {
                return true;
            }
        }
        
        return false;
    }
    
    void blockProcess(const std::string& process) {
        // Extract PID from process string if possible
        size_t pos = process.find(' ');
        std::string processName = (pos != std::string::npos) ? process.substr(0, pos) : process;
        
        std::string cmd = "pkill -9 -f \"" + processName + "\" 2>/dev/null";
        std::string result = LinuxUtils::executeCommand(cmd);
        
        if (!result.empty()) {
            logger.log("HIGH", "ProcessMonitor", 
                      "Blocked process: " + processName, 4);
        }
    }
    
    void checkProcessBehavior(const std::string& process) {
        // Monitor process for suspicious behavior
        // This is a simplified version - real implementation would
        // track file operations per process
        
        std::lock_guard<std::mutex> lock(processMutex);
        processOperationCount[process]++;
        
        if (processOperationCount[process] > config.maxFileRenamesPerMinute * 5) {
            logger.log("MEDIUM", "ProcessMonitor", 
                      "Process performing many operations: " + process, 3);
            processOperationCount[process] = 0; // Reset counter
        }
    }
};

// ==================== BACKUP MANAGER ====================
class BackupManager {
private:
    Config& config;
    Logger& logger;
    std::atomic<bool> running{true};
    std::thread backupThread;
    
public:
    BackupManager(Config& cfg, Logger& log) : config(cfg), logger(log) {}
    
    ~BackupManager() {
        stop();
    }
    
    void start() {
        backupThread = std::thread([this]() { backupLoop(); });
        logger.log("INFO", "BackupManager", "Backup system started");
    }
    
    void stop() {
        running = false;
        if (backupThread.joinable()) {
            backupThread.join();
        }
        logger.log("INFO", "BackupManager", "Backup system stopped");
    }
    
    bool createBackup(const std::string& sourcePath, const std::string& backupName = "") {
        if (!fs::exists(sourcePath)) {
            logger.log("WARNING", "BackupManager", 
                      "Backup source does not exist: " + sourcePath, 2);
            return false;
        }
        
        try {
            // Create backup directory with timestamp
            auto now = std::chrono::system_clock::now();
            auto timestamp = std::chrono::duration_cast<std::chrono::seconds>(
                now.time_since_epoch()).count();
            
            std::string backupId = backupName.empty() ? 
                                  std::to_string(timestamp) : backupName;
            
            std::string backupDir = config.backupPath + "/" + backupId;
            fs::create_directories(backupDir);
            
            // Simple copy for demonstration
            // In production, use rsync or tar for efficiency
            if (fs::is_directory(sourcePath)) {
                fs::copy(sourcePath, backupDir, fs::copy_options::recursive | 
                          fs::copy_options::overwrite_existing);
            } else {
                fs::copy(sourcePath, backupDir / fs::path(sourcePath).filename(), 
                        fs::copy_options::overwrite_existing);
            }
            
            // Calculate backup size
            uintmax_t size = 0;
            for (const auto& entry : fs::recursive_directory_iterator(backupDir)) {
                if (entry.is_regular_file()) {
                    size += entry.file_size();
                }
            }
            
            logger.log("INFO", "BackupManager", 
                      "Backup created: " + sourcePath + " -> " + backupDir + 
                      " (Size: " + std::to_string(size / 1024 / 1024) + " MB)", 1);
            
            // Clean old backups
            cleanupOldBackups();
            
            return true;
            
        } catch (const std::exception& e) {
            logger.log("ERROR", "BackupManager", 
                      "Backup failed for " + sourcePath + ": " + e.what(), 3);
            return false;
        }
    }
    
    std::vector<std::string> listBackups() {
        std::vector<std::string> backups;
        try {
            for (const auto& entry : fs::directory_iterator(config.backupPath)) {
                if (entry.is_directory()) {
                    backups.push_back(entry.path().filename().string());
                }
            }
            
            // Sort by timestamp (newest first)
            std::sort(backups.rbegin(), backups.rend());
            
        } catch (...) {
            // Directory might not exist
        }
        return backups;
    }
    
    bool restoreBackup(const std::string& backupId, const std::string& targetPath) {
        std::string backupDir = config.backupPath + "/" + backupId;
        
        if (!fs::exists(backupDir)) {
            logger.log("ERROR", "BackupManager", 
                      "Backup not found: " + backupId, 3);
            return false;
        }
        
        try {
            // Ask for confirmation
            std::cout << "\n⚠️  WARNING: This will overwrite files in: " << targetPath << std::endl;
            std::cout << "Type 'YES' to confirm: ";
            std::string confirmation;
            std::cin >> confirmation;
            
            if (confirmation != "YES") {
                std::cout << "Restore cancelled." << std::endl;
                return false;
            }
            
            // Restore files
            if (fs::exists(targetPath)) {
                // Backup existing files before overwriting
                std::string tempBackup = config.backupPath + "/temp_restore_" + 
                                       std::to_string(std::time(nullptr));
                fs::copy(targetPath, tempBackup, fs::copy_options::recursive);
                logger.log("INFO", "BackupManager", 
                          "Created temporary backup before restore: " + tempBackup, 1);
            }
            
            // Copy backup to target
            fs::copy(backupDir, targetPath, fs::copy_options::recursive | 
                      fs::copy_options::overwrite_existing);
            
            logger.log("INFO", "BackupManager", 
                      "Restored backup " + backupId + " to " + targetPath, 1);
            
            return true;
            
        } catch (const std::exception& e) {
            logger.log("ERROR", "BackupManager", 
                      "Restore failed: " + std::string(e.what()), 3);
            return false;
        }
    }
    
private:
    void backupLoop() {
        while (running) {
            // Create scheduled backups
            for (const auto& path : config.protectedPaths) {
                if (fs::exists(path)) {
                    createBackup(path);
                }
            }
            
            // Sleep until next backup interval
            std::this_thread::sleep_for(
                std::chrono::minutes(config.backupIntervalMinutes));
        }
    }
    
    void cleanupOldBackups() {
        try {
            std::vector<fs::path> backups;
            for (const auto& entry : fs::directory_iterator(config.backupPath)) {
                if (entry.is_directory()) {
                    backups.push_back(entry.path());
                }
            }
            
            // Sort by modification time (oldest first)
            std::sort(backups.begin(), backups.end(),
                     [](const fs::path& a, const fs::path& b) {
                         return fs::last_write_time(a) < fs::last_write_time(b);
                     });
            
            // Keep only the most recent N backups
            while (backups.size() > config.maxBackupVersions) {
                std::string backupName = backups.front().filename().string();
                fs::remove_all(backups.front());
                backups.erase(backups.begin());
                
                logger.log("INFO", "BackupManager", 
                          "Removed old backup: " + backupName, 1);
            }
            
        } catch (...) {
            // Ignore cleanup errors
        }
    }
};
// ==================== SYSTEM HEALTH CHECK ====================
class SystemHealth {
private:
    Logger& logger;
    std::atomic<bool> running{true};
    std::thread healthThread;
    
public:
    SystemHealth(Logger& log) : logger(log) {}
    
    ~SystemHealth() {
        stop();
    }
    
    void start() {
        healthThread = std::thread([this]() { healthLoop(); });
        logger.log("INFO", "SystemHealth", "System health monitoring started");
    }
    
    void stop() {
        running = false;
        if (healthThread.joinable()) {
            healthThread.join();
        }
        logger.log("INFO", "SystemHealth", "System health monitoring stopped");
    }
    
    void checkNow() {
        checkDiskSpace();
        checkMemory();
        checkProcessCount();
        checkNetwork();
    }
    
private:
    void healthLoop() {
        while (running) {
            checkNow();
            std::this_thread::sleep_for(std::chrono::minutes(5));
        }
    }
    
    void checkDiskSpace() {
        std::string cmd = "df -h / | tail -1 | awk '{print $5}' | sed 's/%//'";
        std::string result = LinuxUtils::executeCommand(cmd);
        
        if (!result.empty()) {
            try {
                int usedPercent = std::stoi(result);
                if (usedPercent > 90) {
                    logger.log("HIGH", "SystemHealth", 
                              "Critical disk space: " + result + "% used", 4);
                } else if (usedPercent > 80) {
                    logger.log("MEDIUM", "SystemHealth", 
                              "High disk space: " + result + "% used", 3);
                }
            } catch (...) {
                // Ignore conversion errors
            }
        }
    }
    
    void checkMemory() {
        std::string cmd = "free | grep Mem | awk '{printf \"%.1f\", $3/$2 * 100}'";
        std::string result = LinuxUtils::executeCommand(cmd);
        
        if (!result.empty()) {
            try {
                float memUsage = std::stof(result);
                if (memUsage > 90.0) {
                    logger.log("HIGH", "SystemHealth", 
                              "Critical memory usage: " + result + "%", 4);
                } else if (memUsage > 80.0) {
                    logger.log("MEDIUM", "SystemHealth", 
                              "High memory usage: " + result + "%", 3);
                }
            } catch (...) {
                // Ignore conversion errors
            }
        }
    }
    
    void checkProcessCount() {
        std::string cmd = "ps aux | wc -l";
        std::string result = LinuxUtils::executeCommand(cmd);
        
        if (!result.empty()) {
            try {
                int processCount = std::stoi(result);
                if (processCount > 500) {
                    logger.log("MEDIUM", "SystemHealth", 
                              "High process count: " + result, 3);
                }
            } catch (...) {
                // Ignore conversion errors
            }
        }
    }
    
    void checkNetwork() {
        // Check for suspicious network connections
        std::string cmd = "netstat -tunap 2>/dev/null | grep ESTABLISHED | wc -l";
        std::string result = LinuxUtils::executeCommand(cmd);
        
        if (!result.empty()) {
            try {
                int connections = std::stoi(result);
                if (connections > 1000) {
                    logger.log("MEDIUM", "SystemHealth", 
                              "High network connections: " + result, 3);
                }
            } catch (...) {
                // Ignore conversion errors
            }
        }
    }
};
// ==================== MAIN RANSOMGUARD CLASS ====================
class RansomGuard {
private:
    Config config;
    Logger logger;
    FileMonitor fileMonitor;
    ProcessMonitor processMonitor;
    BackupManager backupManager;
    SystemHealth systemHealth;
    
    std::atomic<bool> running{false};
    
public:
    RansomGuard() : 
        fileMonitor(config, logger),
        processMonitor(config, logger),
        backupManager(config, logger),
        systemHealth(logger) {
        
        // Set up configuration based on user
        std::string homeDir = LinuxUtils::getHomeDirectory();
        config.protectedPaths.push_back(homeDir);
        
        // Create necessary directories
        fs::create_directories(config.backupPath);
        fs::create_directories(config.logPath);
        fs::create_directories(config.quarantinePath);
    }
    
    void start() {
        if (running) {
            std::cout << "RansomGuard is already running!" << std::endl;
            return;
        }
        
        running = true;
        
        std::cout << R"(
     ____             _                         _ 
    |  _ \ __ _ _ __ | | ____ _ _ __ ___  __ _| |
    | |_) / _` | '_ \| |/ / _` | '__/ __|/ _` | |
    |  _ < (_| | | | |   < (_| | |  \__ \ (_| | |
    |_| \_\__,_|_| |_|_|\_\__,_|_|  |___/\__,_|_|
                                                  
           Linux Ransomware Defense System
           No SQLite Required - Portable Version
    )" << std::endl;
        
        std::cout << "\n=== STARTING RANSOMGUARD ===" << std::endl;
        std::cout << "User: " << LinuxUtils::getCurrentUser() << std::endl;
        std::cout << "Home: " << LinuxUtils::getHomeDirectory() << std::endl;
        std::cout << "Running as root: " << (LinuxUtils::isRoot() ? "Yes" : "No") << std::endl;
        std::cout << "Log file: " << config.logPath + "/ransomguard.log" << std::endl;
        std::cout << "Backup directory: " << config.backupPath << std::endl;
        std::cout << "Protected paths:" << std::endl;
        for (const auto& path : config.protectedPaths) {
            std::cout << "  - " << path << std::endl;
        }
        
         // Start all components
        fileMonitor.start();
        processMonitor.start();
        backupManager.start();
        systemHealth.start();
        
        std::cout << "\n[✓] RansomGuard is now active!" << std::endl;
        std::cout << "Press Enter to return to menu..." << std::endl;
    }
    
    void stop() {
        if (!running) {
            std::cout << "RansomGuard is not running!" << std::endl;
            return;
        }
        
        running = false;
        
        fileMonitor.stop();
        processMonitor.stop();
        backupManager.stop();
        systemHealth.stop();
        
        logger.log("INFO", "RansomGuard", "System stopped by user");
        std::cout << "[!] RansomGuard stopped" << std::endl;
    }
    
    void backupNow() {
        std::cout << "[*] Creating manual backups..." << std::endl;
        for (const auto& path : config.protectedPaths) {
            std::cout << "  Backing up: " << path << "..." << std::endl;
            if (backupManager.createBackup(path, "manual_" + std::to_string(time(nullptr)))) {
                std::cout << "  [✓] Success" << std::endl;
            } else {
                std::cout << "  [✗] Failed" << std::endl;
            }
        }
    }
    
    void restoreBackup() {
        auto backups = backupManager.listBackups();
        
        if (backups.empty()) {
            std::cout << "[!] No backups available!" << std::endl;
            return;
        }
        
        std::cout << "\nAvailable backups:" << std::endl;
        for (size_t i = 0; i < backups.size(); i++) {
            std::cout << "  " << (i+1) << ". " << backups[i] << std::endl;
        }
        
        std::cout << "\nSelect backup to restore (0 to cancel): ";
        int choice;
        std::cin >> choice;
        
        if (choice > 0 && choice <= backups.size()) {
            std::cout << "Enter target path (e.g., /home/user): ";
            std::string targetPath;
            std::cin >> targetPath;
            
            if (backupManager.restoreBackup(backups[choice-1], targetPath)) {
                std::cout << "[✓] Restore completed" << std::endl;
            }
        }
    }
    
    void showLogs() {
        auto logs = logger.getRecentLogs(20);
        
        std::cout << "\n=== RECENT LOGS (last 20 entries) ===" << std::endl;
        for (const auto& log : logs) {
            std::cout << log << std::endl;
        }
    }
    
    void systemStatus() {
        std::cout << "\n=== SYSTEM STATUS ===" << std::endl;
        std::cout << "RansomGuard running: " << (running ? "Yes" : "No") << std::endl;
        
        // Check directories
        std::cout << "\nDirectories:" << std::endl;
        std::cout << "  Backup: " << config.backupPath 
                  << (fs::exists(config.backupPath) ? " ✓" : " ✗") << std::endl;
        std::cout << "  Logs: " << config.logPath 
                  << (fs::exists(config.logPath) ? " ✓" : " ✗") << std::endl;
        std::cout << "  Quarantine: " << config.quarantinePath 
                  << (fs::exists(config.quarantinePath) ? " ✓" : " ✗") << std::endl;
        
        // Show backup count
        auto backups = backupManager.listBackups();
        std::cout << "\nBackups available: " << backups.size() << std::endl;
        if (!backups.empty()) {
            std::cout << "Latest backup: " << backups.front() << std::endl;
        }
        
        // Quick system check
        std::cout << "\nQuick system check:" << std::endl;
        systemHealth.checkNow();
    }
    
    void viewQuarantine() {
        std::string quarantineLog = config.quarantinePath + "/quarantine.log";
        
        if (fs::exists(quarantineLog)) {
            std::cout << "\n=== QUARANTINE LOG ===" << std::endl;
            std::ifstream file(quarantineLog);
            if (file.is_open()) {
                std::string line;
                while (std::getline(file, line)) {
                    std::cout << line << std::endl;
                }
                file.close();
            }
        } else {
            std::cout << "No quarantine log found." << std::endl;
        }
        
        // List quarantined files
        std::cout << "\n=== QUARANTINED FILES ===" << std::endl;
        int count = 0;
        for (const auto& entry : fs::directory_iterator(config.quarantinePath)) {
            if (entry.is_regular_file() && entry.path().filename() != "quarantine.log") {
                std::cout << "  - " << entry.path().filename() << std::endl;
                count++;
            }
        }
        std::cout << "Total: " << count << " files" << std::endl;
    }
};
// ==================== MAIN FUNCTION ====================
int main() {
    // Check if we have necessary permissions
    if (!LinuxUtils::isRoot()) {
        std::cout << "⚠️  Warning: Not running as root. Some features may be limited." << std::endl;
        std::cout << "   Consider running with sudo for full functionality." << std::endl;
        std::cout << "   Press Enter to continue anyway..." << std::endl;
        std::cin.ignore();
    }
    
    RansomGuard guard;
    
    while (true) {
        std::cout << R"(
╔══════════════════════════════════════╗
║        RANSOMGUARD MENU              ║
╠══════════════════════════════════════╣
║  1. Start Protection                 ║
║  2. Stop Protection                  ║
║  3. Backup Now                       ║
║  4. Restore from Backup              ║
║  5. View Logs                        ║
║  6. System Status                    ║
║  7. View Quarantine                  ║
║  8. Quick Scan                       ║
║  9. Exit                             ║
╚══════════════════════════════════════╝
        )" << std::endl;
        
        std::cout << "Select option: ";
        int choice;
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                guard.start();
                break;
                
            case 2:
                guard.stop();
                break;
                
            case 3:
                guard.backupNow();
                break;
                
            case 4:
                guard.restoreBackup();
                break;
                
            case 5:
                guard.showLogs();
                break;
                
            case 6:
                guard.systemStatus();
                break;
                
            case 7:
                guard.viewQuarantine();
                break;
                
            case 8:
                std::cout << "[*] Quick scan not implemented in this version." << std::endl;
                std::cout << "    Full protection includes continuous scanning." << std::endl;
                break;
                
            case 9:
                guard.stop();
                std::cout << "Goodbye! Stay secure!" << std::endl;
                return 0;
                
            default:
                std::cout << "Invalid option!" << std::endl;
        }
        
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
    
    return 0;
}
