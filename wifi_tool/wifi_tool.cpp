#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <map>

using namespace std;

// ============= COLORS =============
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

// ============= WIFI NETWORK INFO =============

struct WiFiNetwork {
    string ssid;
    string bssid;
    int frequency;
    int signal;
    string security;
    int quality;
};

// ============= WIFI ANALYZER =============

class WiFiAnalyzer {
public:
    // Scan WiFi networks using Android WiFi
    vector<WiFiNetwork> scanNetworks() {
        cout << CYAN << "\n[*] Scanning WiFi networks..." << RESET << endl;
        
        vector<WiFiNetwork> networks;
        
        // Use termux-wifi-scaninfo (Termux API)
        system("termux-wifi-scaninfo > /tmp/wifi_scan.json 2>/dev/null");
        
        // Parse results
        ifstream file("/tmp/wifi_scan.json");
        if(file.is_open()) {
            string line, fullJson;
            while(getline(file, line)) {
                fullJson += line;
            }
            file.close();
            
            // Simple JSON parsing (basic)
            networks = parseWiFiJson(fullJson);
        } else {
            // Fallback: Use native Android commands
            cout << YELLOW << "[*] Using alternative method..." << RESET << endl;
            networks = scanWithNative();
        }
        
        return networks;
    }
    
    // Get current WiFi info
    void getCurrentWiFiInfo() {
        cout << CYAN << "\n[*] Current WiFi Connection Info:" << RESET << endl;
        
        system("termux-wifi-connectioninfo 2>/dev/null");
    }
    
    // Check WiFi security
    void analyzeSecurityLevel(const WiFiNetwork& network) {
        cout << "\n" << BOLD << CYAN << "═══ SECURITY ANALYSIS ═══" << RESET << endl;
        cout << "Network: " << network.ssid << endl;
        cout << "Security: " << network.security << endl;
        
        if(network.security.find("WEP") != string::npos) {
            cout << RED << "\n[!!!] CRITICAL: WEP Encryption" << RESET << endl;
            cout << RED << "  • Extremely weak, crackable in seconds" << RESET << endl;
            cout << RED << "  • Should NEVER be used" << RESET << endl;
            cout << GREEN << "  ✓ Recommendation: Upgrade to WPA2 or WPA3" << RESET << endl;
        }
        else if(network.security.find("WPA") != string::npos && 
                network.security.find("WPA2") == string::npos) {
            cout << YELLOW << "\n[!] WARNING: WPA1 Encryption" << RESET << endl;
            cout << YELLOW << "  • Outdated, has known vulnerabilities" << RESET << endl;
            cout << YELLOW << "  • Can be cracked with dictionary attacks" << RESET << endl;
            cout << GREEN << "  ✓ Recommendation: Upgrade to WPA2-AES" << RESET << endl;
        }
        else if(network.security.find("WPA2") != string::npos) {
            if(network.security.find("PSK") != string::npos) {
                cout << YELLOW << "\n[*] MODERATE: WPA2-PSK" << RESET << endl;
                cout << "  • Good encryption standard" << RESET << endl;
                cout << "  • Vulnerable to brute force with weak password" << RESET << endl;
                cout << "  • Susceptible to KRACK attack (if not patched)" << RESET << endl;
                cout << GREEN << "  ✓ Recommendation: Use strong password (20+ chars)" << RESET << endl;
            } else {
                cout << GREEN << "\n[+] GOOD: WPA2-Enterprise" << RESET << endl;
                cout << "  • Strong authentication" << RESET << endl;
                cout << "  • Individual user credentials" << RESET << endl;
                cout << "  • Certificate-based" << RESET << endl;
            }
        }
        else if(network.security.find("WPA3") != string::npos) {
            cout << GREEN << "\n[++] EXCELLENT: WPA3" << RESET << endl;
            cout << "  • Latest security standard" << RESET << endl;
            cout << "  • Resistant to brute force" << RESET << endl;
            cout << "  • Forward secrecy" << RESET << endl;
            cout << "  • Protected Management Frames" << RESET << endl;
        }
        else if(network.security == "OPEN" || network.security == "[ESS]") {
            cout << RED << "\n[!!!] CRITICAL: Open Network (No Encryption)" << RESET << endl;
            cout << RED << "  • NO SECURITY AT ALL" << RESET << endl;
            cout << RED << "  • All traffic visible to anyone" << RESET << endl;
            cout << RED << "  • Passwords can be stolen easily" << RESET << endl;
            cout << RED << "  • Man-in-the-middle attacks trivial" << RESET << endl;
            cout << GREEN << "  ✓ URGENT: Enable WPA2 or WPA3 immediately!" << RESET << endl;
        }
    }
    
    // Display networks
    void displayNetworks(const vector<WiFiNetwork>& networks) {
        if(networks.empty()) {
            cout << YELLOW << "[!] No networks found" << RESET << endl;
            return;
        }
        
        cout << "\n" << BOLD << CYAN << "═══════════════════════════════════════════════════════" << RESET << endl;
        cout << BOLD << "              DETECTED WIFI NETWORKS" << RESET << endl;
        cout << BOLD << CYAN << "═══════════════════════════════════════════════════════" << RESET << endl;
        
        cout << "\n";
        printf("%-4s %-25s %-8s %-20s %-8s\n", "#", "SSID", "SIGNAL", "SECURITY", "RISK");
        cout << "───────────────────────────────────────────────────────" << endl;
        
        for(size_t i = 0; i < networks.size(); i++) {
            string riskLevel = assessRisk(networks[i]);
            string color = getRiskColor(riskLevel);
            
            cout << color;
            printf("%-4zu %-25s %-8d %-20s %-8s\n",
                   i + 1,
                   networks[i].ssid.substr(0, 25).c_str(),
                   networks[i].signal,
                   networks[i].security.substr(0, 20).c_str(),
                   riskLevel.c_str());
            cout << RESET;
        }
        
        cout << "───────────────────────────────────────────────────────" << endl;
    }
    
    // Test WiFi password strength
    void testPasswordStrength() {
        cout << "\n" << BOLD << "=== WiFi Password Security Test ===" << RESET << endl;
        cout << "Enter your WiFi password to test (not stored): ";
        
        string password;
        getline(cin, password);
        
        int score = 0;
        vector<string> issues;
        vector<string> good;
        
        // Length
        if(password.length() < 8) {
            issues.push_back("Too short (minimum 12 characters recommended)");
        } else if(password.length() < 12) {
            issues.push_back("Short (12+ characters recommended)");
            score += 20;
        } else if(password.length() >= 20) {
            good.push_back("Excellent length (20+ characters)");
            score += 40;
        } else {
            good.push_back("Good length");
            score += 30;
        }
        
        // Character variety
        bool hasLower = false, hasUpper = false;
        bool hasDigit = false, hasSpecial = false;
        
        for(char c : password) {
            if(islower(c)) hasLower = true;
            else if(isupper(c)) hasUpper = true;
            else if(isdigit(c)) hasDigit = true;
            else hasSpecial = true;
        }
        
        int variety = hasLower + hasUpper + hasDigit + hasSpecial;
        if(variety == 4) {
            good.push_back("Uses all character types");
            score += 30;
        } else {
            issues.push_back("Missing character types (use upper, lower, numbers, symbols)");
            score += variety * 5;
        }
        
        // Common patterns
        if(password.find("123") != string::npos ||
           password.find("abc") != string::npos ||
           password.find("password") != string::npos) {
            issues.push_back("Contains common patterns");
            score -= 20;
        } else {
            score += 20;
        }
        
        // Estimate crack time
        double seconds = estimateCrackTime(password);
        
        cout << "\n" << BOLD << "Results:" << RESET << endl;
        cout << "Score: " << score << "/100" << endl;
        
        if(!good.empty()) {
            cout << GREEN << "\nStrengths:" << RESET << endl;
            for(const auto& g : good) {
                cout << GREEN << "  ✓ " << g << RESET << endl;
            }
        }
        
        if(!issues.empty()) {
            cout << YELLOW << "\nWeaknesses:" << RESET << endl;
            for(const auto& i : issues) {
                cout << YELLOW << "  ! " << i << RESET << endl;
            }
        }
        
        cout << "\n" << BOLD << "Estimated crack time:" << RESET << endl;
        if(seconds < 60) {
            cout << RED << "  CRITICAL: " << seconds << " seconds" << RESET << endl;
        } else if(seconds < 3600) {
            cout << RED << "  HIGH RISK: " << seconds/60 << " minutes" << RESET << endl;
        } else if(seconds < 86400) {
            cout << YELLOW << "  MEDIUM: " << seconds/3600 << " hours" << RESET << endl;
        } else if(seconds < 31536000) {
            cout << GREEN << "  Good: " << seconds/86400 << " days" << RESET << endl;
        } else {
            cout << GREEN << "  Excellent: " << seconds/31536000 << " years" << RESET << endl;
        }
    }
    
    // Educational Evil Twin demo
    void demonstrateEvilTwinConcept() {
        cout << "\n" << BOLD << RED << "═══ EVIL TWIN ATTACK - EDUCATIONAL DEMO ═══" << RESET << endl;
        
        cout << "\n" << BOLD << "What is an Evil Twin Attack?" << RESET << endl;
        cout << "An Evil Twin is a fake WiFi access point that looks identical to a legitimate one.\n";
        cout << "Attackers use it to intercept traffic and steal credentials.\n";
        
        cout << "\n" << BOLD << "How it works:" << RESET << endl;
        cout << "1. Attacker scans for target network" << endl;
        cout << "2. Creates fake AP with SAME SSID" << endl;
        cout << "3. Uses stronger signal or deauth attack" << endl;
        cout << "4. Victims connect to fake AP" << endl;
        cout << "5. Attacker shows fake login page" << endl;
        cout << "6. Victim enters password" << endl;
        cout << "7. Attacker captures password" << endl;
        
        cout << "\n" << BOLD << RED << "Why it's dangerous:" << RESET << endl;
        cout << RED << "  • Works on ANY WiFi network" << RESET << endl;
        cout << RED << "  • Victims can't tell difference" << RESET << endl;
        cout << RED << "  • Can steal ALL credentials" << RESET << endl;
        cout << RED << "  • Can intercept ALL traffic" << RESET << endl;
        
        cout << "\n" << BOLD << GREEN << "How to protect yourself:" << RESET << endl;
        cout << GREEN << "  ✓ Use VPN on public WiFi" << RESET << endl;
        cout << GREEN << "  ✓ Verify network certificates" << RESET << endl;
        cout << GREEN << "  ✓ Don't auto-connect to WiFi" << RESET << endl;
        cout << GREEN << "  ✓ Check for unexpected disconnections" << RESET << endl;
        cout << GREEN << "  ✓ Use WPA3 if available" << RESET << endl;
        cout << GREEN << "  ✓ Enable 'Ask to join networks'" << RESET << endl;
        
        cout << "\n" << YELLOW << "Simulating attack scenario..." << RESET << endl;
        this_thread::sleep_for(chrono::seconds(1));
        
        cout << "\n" << CYAN << "[Attacker] Scanning networks..." << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        cout << CYAN << "[Attacker] Target found: 'HomeWiFi'" << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        cout << CYAN << "[Attacker] Creating Evil Twin 'HomeWiFi'" << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        cout << YELLOW << "[Victim] Sees two 'HomeWiFi' networks" << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        cout << YELLOW << "[Victim] Connects to stronger signal (Evil Twin)" << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        cout << YELLOW << "[Victim] Sees 'Enter WiFi Password' page" << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        cout << YELLOW << "[Victim] Enters password: ********" << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        cout << RED << "[Attacker] PASSWORD CAPTURED!" << RESET << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        cout << RED << "[Attacker] Now has full network access" << RESET << endl;
        
        cout << "\n" << BOLD << "This is why YOU need:" << RESET << endl;
        cout << "  1. Strong WiFi passwords" << endl;
        cout << "  2. WPA2/WPA3 encryption" << endl;
        cout << "  3. VPN for sensitive data" << endl;
        cout << "  4. Network monitoring" << endl;
    }
    
    // Generate security report
    void generateSecurityReport(const vector<WiFiNetwork>& networks) {
        cout << "\n" << BOLD << CYAN << "═══════════════════════════════════════" << RESET << endl;
        cout << BOLD << "     WIFI SECURITY ASSESSMENT REPORT" << RESET << endl;
        cout << BOLD << CYAN << "═══════════════════════════════════════" << RESET << endl;
        
        int critical = 0, high = 0, medium = 0, low = 0;
        
        for(const auto& net : networks) {
            string risk = assessRisk(net);
            if(risk == "CRITICAL") critical++;
            else if(risk == "HIGH") high++;
            else if(risk == "MEDIUM") medium++;
            else low++;
        }
        
        cout << "\n" << BOLD << "Summary:" << RESET << endl;
        cout << "Total networks detected: " << networks.size() << endl;
        cout << RED << "Critical risk: " << critical << RESET << endl;
        cout << RED << "High risk: " << high << RESET << endl;
        cout << YELLOW << "Medium risk: " << medium << RESET << endl;
        cout << GREEN << "Low risk: " << low << RESET << endl;
        
        if(critical > 0 || high > 0) {
            cout << "\n" << RED << BOLD << "[!!!] SECURITY ISSUES DETECTED" << RESET << endl;
            cout << "Your environment has insecure WiFi networks." << endl;
            cout << "Recommendations:" << endl;
            cout << "  1. Avoid connecting to open networks" << endl;
            cout << "  2. Use VPN on public WiFi" << endl;
            cout << "  3. Disable auto-connect" << endl;
            cout << "  4. Update YOUR network security" << endl;
        } else {
            cout << "\n" << GREEN << "[+] Good security posture" << RESET << endl;
            cout << "No critical security issues detected." << endl;
        }
        
        // Save to file
        ofstream report("wifi_security_report.txt");
        report << "WiFi Security Assessment Report\n";
        report << "================================\n\n";
        report << "Total Networks: " << networks.size() << "\n";
        report << "Critical: " << critical << "\n";
        report << "High: " << high << "\n";
        report << "Medium: " << medium << "\n";
        report << "Low: " << low << "\n\n";
        
        report << "Detailed Findings:\n";
        report << "==================\n\n";
        
        for(size_t i = 0; i < networks.size(); i++) {
            report << (i+1) << ". " << networks[i].ssid << "\n";
            report << "   Security: " << networks[i].security << "\n";
            report << "   Risk: " << assessRisk(networks[i]) << "\n";
            report << "   Signal: " << networks[i].signal << " dBm\n\n";
        }
        
        report.close();
        
        cout << "\n" << GREEN << "[+] Report saved to: wifi_security_report.txt" << RESET << endl;
    }
    
private:
    vector<WiFiNetwork> parseWiFiJson(const string& json) {
        vector<WiFiNetwork> networks;
        // Simple JSON parsing - in production use proper JSON library
        // This is a simplified version
        return networks;
    }
    
    vector<WiFiNetwork> scanWithNative() {
        vector<WiFiNetwork> networks;
        
        // Try using su and iw/iwlist
        system("su -c 'iw dev wlan0 scan' > /tmp/wifi_native.txt 2>&1");
        
        // Parse output
        ifstream file("/tmp/wifi_native.txt");
        string line;
        WiFiNetwork current;
        
        while(getline(file, line)) {
            if(line.find("SSID:") != string::npos) {
                if(!current.ssid.empty()) {
                    networks.push_back(current);
                    current = WiFiNetwork();
                }
                current.ssid = line.substr(line.find(":") + 2);
            }
            else if(line.find("signal:") != string::npos) {
                // Parse signal strength
            }
        }
        
        if(!current.ssid.empty()) {
            networks.push_back(current);
        }
        
        file.close();
        return networks;
    }
    
    string assessRisk(const WiFiNetwork& network) {
        if(network.security.find("OPEN") != string::npos || 
           network.security == "[ESS]") {
            return "CRITICAL";
        }
        if(network.security.find("WEP") != string::npos) {
            return "CRITICAL";
        }
        if(network.security.find("WPA") != string::npos && 
           network.security.find("WPA2") == string::npos && 
           network.security.find("WPA3") == string::npos) {
            return "HIGH";
        }
        if(network.security.find("WPA2") != string::npos) {
            return "MEDIUM";
        }
        if(network.security.find("WPA3") != string::npos) {
            return "LOW";
        }
        return "MEDIUM";
    }
    
    string getRiskColor(const string& risk) {
        if(risk == "CRITICAL") return RED;
        if(risk == "HIGH") return RED;
        if(risk == "MEDIUM") return YELLOW;
        return GREEN;
    }
    
    double estimateCrackTime(const string& password) {
        int charSet = 0;
        bool hasLower = false, hasUpper = false;
        bool hasDigit = false, hasSpecial = false;
        
        for(char c : password) {
            if(islower(c)) hasLower = true;
            else if(isupper(c)) hasUpper = true;
            else if(isdigit(c)) hasDigit = true;
            else hasSpecial = true;
        }
        
        if(hasLower) charSet += 26;
        if(hasUpper) charSet += 26;
        if(hasDigit) charSet += 10;
        if(hasSpecial) charSet += 32;
        
        if(charSet == 0) return 0;
        
        double combinations = 1;
        for(size_t i = 0; i < password.length(); i++) {
            combinations *= charSet;
        }
        
        const long long attemptsPerSecond = 1000000; // 1M/sec for WiFi
        return combinations / (2.0 * attemptsPerSecond);
    }
};

// ============= MAIN =============

void printBanner() {
    cout << BOLD << CYAN;
    cout << R"(
╔══════════════════════════════════════════════════╗
║                                                  ║
║      WiFi Security Analyzer for Termux          ║
║         Educational Security Tool                ║
║                                                  ║
╚══════════════════════════════════════════════════╝
    )" << RESET << endl;
}

void printMenu() {
    cout << "\n" << BOLD << "=== Main Menu ===" << RESET << endl;
    cout << "1. Scan WiFi Networks" << endl;
    cout << "2. Analyze Network Security" << endl;
    cout << "3. Test Password Strength" << endl;
    cout << "4. View Current WiFi Info" << endl;
    cout << "5. Evil Twin Attack Demo (Educational)" << endl;
    cout << "6. Generate Security Report" << endl;
    cout << "7. Security Tips & Best Practices" << endl;
    cout << "0. Exit" << endl;
    cout << "\nChoice: ";
}

void showSecurityTips() {
    cout << "\n" << BOLD << GREEN << "═══ WIFI SECURITY BEST PRACTICES ═══" << RESET << endl;
    
    cout << "\n" << BOLD << "For YOUR WiFi Network:" << RESET << endl;
    cout << GREEN << "  ✓ Use WPA3 (or WPA2 if WPA3 unavailable)" << RESET << endl;
    cout << GREEN << "  ✓ Strong password: 20+ characters, mixed types" << RESET << endl;
    cout << GREEN << "  ✓ Change default admin password" << RESET << endl;
    cout << GREEN << "  ✓ Disable WPS" << RESET << endl;
    cout << GREEN << "  ✓ Hide SSID (minor protection)" << RESET << endl;
    cout << GREEN << "  ✓ Enable MAC filtering" << RESET << endl;
    cout << GREEN << "  ✓ Regular firmware updates" << RESET << endl;
    cout << GREEN << "  ✓ Separate guest network" << RESET << endl;
    
    cout << "\n" << BOLD << "When Using Public WiFi:" << RESET << endl;
    cout << GREEN << "  ✓ Always use VPN" << RESET << endl;
    cout << GREEN << "  ✓ Verify network name with staff" << RESET << endl;
    cout << GREEN << "  ✓ Disable auto-connect" << RESET << endl;
    cout << GREEN << "  ✓ Use HTTPS websites only" << RESET << endl;
    cout << GREEN << "  ✓ Avoid banking/shopping" << RESET << endl;
    cout << GREEN << "  ✓ Forget network after use" << RESET << endl;
    
    cout << "\n" << BOLD << "Red Flags (Possible Evil Twin):" << RESET << endl;
    cout << RED << "  ! Multiple networks with same name" << RESET << endl;
    cout << RED << "  ! Unexpected login prompts" << RESET << endl;
    cout << RED << "  ! Sudden disconnections" << RESET << endl;
    cout << RED << "  ! SSL/Certificate warnings" << RESET << endl;
    cout << RED << "  ! Stronger signal than usual" << RESET << endl;
}
int main() {
    printBanner();
    
    cout << YELLOW << "\n[*] Checking Termux API..." << RESET << endl;
    if(system("which termux-wifi-scaninfo > /dev/null 2>&1") != 0) {
        cout << YELLOW << "[!] Termux API not found" << RESET << endl;
        cout << "Install with: pkg install termux-api" << endl;
        cout << "Also install Termux:API app from F-Droid/Play Store\n" << endl;
    } else {
        cout << GREEN << "[✓] Termux API detected" << RESET << endl;
    }
    
    WiFiAnalyzer analyzer;
    vector<WiFiNetwork> networks;
    
    int choice;
    do {
        printMenu();
        cin >> choice;
        cin.ignore();
        
        switch(choice) {
            case 1: {
                networks = analyzer.scanNetworks();
                analyzer.displayNetworks(networks);
                break;
            }
            
            case 2: {
                if(networks.empty()) {
                    cout << YELLOW << "[!] Scan networks first (option 1)" << RESET << endl;
                    break;
                }
                
                analyzer.displayNetworks(networks);
                cout << "\nSelect network to analyze (1-" << networks.size() << "): ";
                int sel;
                cin >> sel;
                cin.ignore();
                
                if(sel >= 1 && sel <= networks.size()) {
                    analyzer.analyzeSecurityLevel(networks[sel-1]);
                }
                break;
            }
            
            case 3: {
                analyzer.testPasswordStrength();
                break;
            }
            
            case 4: {
                analyzer.getCurrentWiFiInfo();
                break;
            }
            
            case 5: {
                analyzer.demonstrateEvilTwinConcept();
                break;
            }
            
            case 6: {
                if(networks.empty()) {
                    cout << YELLOW << "[!] Scan networks first (option 1)" << RESET << endl;
                    break;
                }
                analyzer.generateSecurityReport(networks);
                break;
            }
            
            case 7: {
                showSecurityTips();
                break;
            }
            
            case 0: {
                cout << GREEN << "\nStay secure!" << RESET << endl;
                break;
            }
            
            default:
                cout << RED << "Invalid choice!" << RESET << endl;
        }
        
    } while(choice != 0);
    
    return 0;
}
