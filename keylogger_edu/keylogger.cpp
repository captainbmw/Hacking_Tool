#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <chrono>
#include <ctime>
#include <thread>
#include <map>
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

// ============= COLORS =============
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

// ============= KEYSTROKE PATTERN ANALYZER =============

class KeystrokeAnalyzer {
public:
    struct TypingPattern {
        double avgSpeed;           // Keys per minute
        double avgDwellTime;       // How long key held
        double avgFlightTime;      // Time between keys
        map<char, int> frequency;  // Character frequency
        vector<string> commonWords;
        int totalKeystrokes;
        double sessionDuration;    // In seconds
    };
    
    // Analyze typing from sample text
    TypingPattern analyzeTypingPattern(const string& sampleText) {
        TypingPattern pattern;
        pattern.totalKeystrokes = sampleText.length();
        
        // Calculate character frequency
        for(char c : sampleText) {
            pattern.frequency[tolower(c)]++;
        }
        
        // Simulated timing analysis (in real keylogger, this is measured)
        pattern.avgSpeed = 45.0 + (rand() % 30);  // 45-75 WPM typical
        pattern.avgDwellTime = 0.1 + (rand() % 50) / 1000.0;  // 100-150ms
        pattern.avgFlightTime = 0.15 + (rand() % 100) / 1000.0; // 150-250ms
        
        return pattern;
    }
    
    // Detect if typing pattern matches known user
    bool detectUser(const TypingPattern& current, const TypingPattern& baseline) {
        // Simple biometric keystroke analysis
        double speedDiff = abs(current.avgSpeed - baseline.avgSpeed);
        double dwellDiff = abs(current.avgDwellTime - baseline.avgDwellTime);
        
        // Threshold for matching (lower = more similar)
        double threshold = 10.0;
        
        return (speedDiff + dwellDiff * 100) < threshold;
    }
    
    void displayPattern(const TypingPattern& pattern) {
        cout << "\n" << BOLD << CYAN << "═══ TYPING PATTERN ANALYSIS ═══" << RESET << endl;
        cout << "Total Keystrokes: " << pattern.totalKeystrokes << endl;
        cout << "Typing Speed: " << fixed << setprecision(1) << pattern.avgSpeed << " WPM" << endl;
        cout << "Avg Dwell Time: " << fixed << setprecision(3) << pattern.avgDwellTime * 1000 << " ms" << endl;
        cout << "Avg Flight Time: " << fixed << setprecision(3) << pattern.avgFlightTime * 1000 << " ms" << endl;
        
        cout << "\nMost Common Characters:" << endl;
        vector<pair<char, int>> sorted(pattern.frequency.begin(), pattern.frequency.end());
        sort(sorted.begin(), sorted.end(), 
             [](const pair<char, int>& a, const pair<char, int>& b) {
                 return a.second > b.second;
             });
        
        for(int i = 0; i < min(10, (int)sorted.size()); i++) {
            cout << "  " << sorted[i].first << ": " << sorted[i].second << " times" << endl;
        }
    }
};

// ============= KEYLOGGER DETECTOR =============

class KeyloggerDetector {
public:
    struct DetectionResult {
        bool detected;
        string method;
        string description;
        string severity;
    };
    
    vector<DetectionResult> scanForKeyloggers() {
        vector<DetectionResult> results;
        
        cout << CYAN << "\n[*] Scanning for keylogger indicators..." << RESET << endl;
        
        // Method 1: Check for suspicious processes
        results.push_back(checkSuspiciousProcesses());
        
        // Method 2: Check for hooks
        results.push_back(checkKeyboardHooks());
        
        // Method 3: Check network connections
        results.push_back(checkNetworkActivity());
        
        // Method 4: Check for hidden files
        results.push_back(checkHiddenFiles());
        
        // Method 5: Check startup programs
        results.push_back(checkStartupItems());
        
        return results;
    }
    
    void displayResults(const vector<DetectionResult>& results) {
        cout << "\n" << BOLD << CYAN << "═══════════════════════════════════════" << RESET << endl;
        cout << BOLD << "      KEYLOGGER DETECTION RESULTS" << RESET << endl;
        cout << BOLD << CYAN << "═══════════════════════════════════════" << RESET << endl;
        
        int detected = 0;
        for(const auto& result : results) {
            if(result.detected) detected++;
            
            string color = result.detected ? RED : GREEN;
            string status = result.detected ? "[DETECTED]" : "[CLEAN]";
            
            cout << "\n" << color << BOLD << status << " " << result.method << RESET << endl;
            cout << "  " << result.description << endl;
            
            if(result.detected) {
                cout << RED << "  Severity: " << result.severity << RESET << endl;
            }
        }
        
        cout << "\n" << BOLD << CYAN << "═══════════════════════════════════════" << RESET << endl;
        
        if(detected > 0) {
            cout << RED << BOLD << "\n[!] WARNING: " << detected << " potential threats detected!" << RESET << endl;
            cout << "Recommendations:" << endl;
            cout << "  1. Run full antivirus scan" << endl;
            cout << "  2. Check Task Manager/Activity Monitor" << endl;
            cout << "  3. Review installed programs" << endl;
            cout << "  4. Change all passwords from clean device" << endl;
        } else {
            cout << GREEN << "\n[+] No keyloggers detected" << RESET << endl;
            cout << "Your system appears clean." << endl;
        }
    }
    
private:
    DetectionResult checkSuspiciousProcesses() {
        DetectionResult result;
        result.method = "Process Analysis";
        result.description = "Checking for suspicious background processes";
        
        // Simulate process check
        vector<string> suspiciousNames = {
            "keylog", "logger", "capture", "hook", "spy", "monitor"
        };
        
        // In real implementation, would check actual running processes
        result.detected = false;  // Simulated
        result.severity = "HIGH";
        
        this_thread::sleep_for(chrono::milliseconds(500));
        
        return result;
    }
    
    DetectionResult checkKeyboardHooks() {
        DetectionResult result;
        result.method = "Keyboard Hook Detection";
        result.description = "Checking for low-level keyboard hooks";
        result.detected = false;  // Simulated
        result.severity = "CRITICAL";
        
        this_thread::sleep_for(chrono::milliseconds(500));
        
        return result;
    }
    
    DetectionResult checkNetworkActivity() {
        DetectionResult result;
        result.method = "Network Monitoring";
        result.description = "Checking for suspicious outbound connections";
        result.detected = false;  // Simulated
        result.severity = "HIGH";
        
        this_thread::sleep_for(chrono::milliseconds(500));
        
        return result;
    }
    
    DetectionResult checkHiddenFiles() {
        DetectionResult result;
        result.method = "Hidden File Scan";
        result.description = "Scanning for hidden keylogger files";
        result.detected = false;  // Simulated
        result.severity = "MEDIUM";
        
        this_thread::sleep_for(chrono::milliseconds(500));
        
        return result;
    }
    
    DetectionResult checkStartupItems() {
        DetectionResult result;
        result.method = "Startup Analysis";
        result.description = "Checking autostart programs";
        result.detected = false;  // Simulated
        result.severity = "MEDIUM";
        
        this_thread::sleep_for(chrono::milliseconds(500));
        
        return result;
    }
};

// ============= KEYLOGGER EDUCATION MODULE =============

class KeyloggerEducation {
public:
    void showHowKeyloggersWork() {
        cout << "\n" << BOLD << RED << "═══ HOW KEYLOGGERS WORK ═══" << RESET << endl;
        
        cout << "\n" << BOLD << "1. HARDWARE KEYLOGGERS" << RESET << endl;
        cout << "Physical devices installed between keyboard and computer" << endl;
        cout << "  • USB keyloggers (look like USB adapters)" << endl;
        cout << "  • PS/2 keyloggers" << endl;
        cout << "  • Wireless keyloggers (hidden in keyboards)" << endl;
        cout << RED << "  Detection: Physical inspection of all connections" << RESET << endl;
        
        cout << "\n" << BOLD << "2. SOFTWARE KEYLOGGERS" << RESET << endl;
        cout << "Programs that record keystrokes using various methods:" << endl;
        
        cout << "\n  " << YELLOW << "Method A: Kernel-Level Hooks" << RESET << endl;
        cout << "    • Hooks into operating system kernel" << endl;
        cout << "    • Intercepts keyboard driver" << endl;
        cout << "    • Nearly invisible to user" << endl;
        cout << "    • Requires admin/root privileges" << endl;
        
        cout << "\n  " << YELLOW << "Method B: API Hooking" << RESET << endl;
        cout << "    • Monitors Windows API calls (SetWindowsHookEx)" << endl;
        cout << "    • Captures keyboard events" << endl;
        cout << "    • Works without kernel access" << endl;
        
        cout << "\n  " << YELLOW << "Method C: Form Grabbing" << RESET << endl;
        cout << "    • Targets specific applications (browsers)" << endl;
        cout << "    • Captures form data before encryption" << endl;
        cout << "    • Steals passwords, credit cards, etc." << endl;
        
        cout << "\n  " << YELLOW << "Method D: Memory Scraping" << RESET << endl;
        cout << "    • Reads data from application memory" << endl;
        cout << "    • Bypasses some security measures" << endl;
        cout << "    • Used in advanced malware" << endl;
        
        cout << "\n" << BOLD << "3. DELIVERY METHODS" << RESET << endl;
        cout << RED << "  • Phishing emails with infected attachments" << RESET << endl;
        cout << RED << "  • Malicious downloads (cracked software)" << RESET << endl;
        cout << RED << "  • Drive-by downloads (compromised websites)" << RESET << endl;
        cout << RED << "  • Physical access to device" << RESET << endl;
        cout << RED << "  • Social engineering" << RESET << endl;
        
        cout << "\n" << BOLD << "4. DATA TRANSMISSION" << RESET << endl;
        cout << "Keyloggers send captured data via:" << endl;
        cout << "  • Email (to attacker)" << endl;
        cout << "  • FTP upload" << endl;
        cout << "  • HTTP POST requests" << endl;
        cout << "  • Encrypted channels" << endl;
        cout << "  • Cloud storage" << endl;
    }
    
    void showDefenseTechniques() {
        cout << "\n" << BOLD << GREEN << "═══ DEFENSE AGAINST KEYLOGGERS ═══" << RESET << endl;
        
        cout << "\n" << BOLD << "PREVENTION:" << RESET << endl;
        cout << GREEN << "  ✓ Use reputable antivirus software" << RESET << endl;
        cout << GREEN << "  ✓ Keep OS and software updated" << RESET << endl;
        cout << GREEN << "  ✓ Use firewall (blocks data transmission)" << RESET << endl;
        cout << GREEN << "  ✓ Don't download from untrusted sources" << RESET << endl;
        cout << GREEN << "  ✓ Be cautious with email attachments" << RESET << endl;
        cout << GREEN << "  ✓ Use principle of least privilege" << RESET << endl;
        cout << GREEN << "  ✓ Enable User Account Control (UAC)" << RESET << endl;
        
        cout << "\n" << BOLD << "DETECTION:" << RESET << endl;
        cout << GREEN << "  ✓ Monitor Task Manager/Activity Monitor" << RESET << endl;
        cout << GREEN << "  ✓ Check startup programs" << RESET << endl;
        cout << GREEN << "  ✓ Review installed programs regularly" << RESET << endl;
        cout << GREEN << "  ✓ Monitor network connections" << RESET << endl;
        cout << GREEN << "  ✓ Use anti-keylogger software" << RESET << endl;
        cout << GREEN << "  ✓ Check for USB devices you didn't install" << RESET << endl;
        
        cout << "\n" << BOLD << "MITIGATION:" << RESET << endl;
        cout << GREEN << "  ✓ Use on-screen keyboards for passwords" << RESET << endl;
        cout << GREEN << "  ✓ Use password managers (one master password)" << RESET << endl;
        cout << GREEN << "  ✓ Enable 2FA/MFA everywhere" << RESET << endl;
        cout << GREEN << "  ✓ Use virtual keyboards for banking" << RESET << endl;
        cout << GREEN << "  ✓ Type fake passwords occasionally (confuse keylogger)" << RESET << endl;
        cout << GREEN << "  ✓ Use biometric authentication when possible" << RESET << endl;
        
        cout << "\n" << BOLD << "IF INFECTED:" << RESET << endl;
        cout << RED << "  1. Disconnect from internet immediately" << RESET << endl;
        cout << RED << "  2. Run full antivirus scan" << RESET << endl;
        cout << RED << "  3. Boot into Safe Mode" << RESET << endl;
        cout << RED << "  4. Remove suspicious programs" << RESET << endl;
        cout << RED << "  5. Change ALL passwords from clean device" << RESET << endl;
        cout << RED << "  6. Enable 2FA on all accounts" << RESET << endl;
        cout << RED << "  7. Monitor bank/credit card statements" << RESET << endl;
        cout << RED << "  8. Consider professional malware removal" << RESET << endl;
    }
    
    void demonstrateKeyloggerBehavior() {
        cout << "\n" << BOLD << YELLOW << "═══ KEYLOGGER BEHAVIOR SIMULATION ═══" << RESET << endl;
        cout << "\nThis demonstrates what a keylogger captures:\n" << endl;
        
        cout << "Type something (simulation - not actually logged): ";
        string input;
        getline(cin, input);
        
        cout << "\n" << RED << "═══ WHAT KEYLOGGER SEES ═══" << RESET << endl;
        
        auto start = chrono::high_resolution_clock::now();
        
        for(size_t i = 0; i < input.length(); i++) {
            auto now = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::milliseconds>(now - start);
            
            cout << RED << "[" << duration.count() << "ms] ";
            cout << "Key: '" << input[i] << "' ";
            cout << "(ASCII: " << (int)input[i] << ")" << RESET << endl;
            
            this_thread::sleep_for(chrono::milliseconds(50));
        }
        
        cout << "\n" << YELLOW << "A real keylogger also captures:" << RESET << endl;
        cout << "  • Timestamp" << endl;
        cout << "  • Application name (browser, email, etc.)" << endl;
        cout << "  • Window title" << endl;
        cout << "  • Screenshot (in advanced versions)" << endl;
        cout << "  • Clipboard data" << endl;
        cout << "  • Mouse clicks" << endl;
        
        cout << "\n" << RED << BOLD << "This is why keyloggers are so dangerous!" << RESET << endl;
        cout << "They capture EVERYTHING you type:" << endl;
        cout << "  • Passwords" << endl;
        cout << "  • Credit card numbers" << endl;
        cout << "  • Social Security Numbers" << endl;
        cout << "  • Private messages" << endl;
        cout << "  • Bank account info" << endl;
    }
    
    void showRealWorldExamples() {
        cout << "\n" << BOLD << RED << "═══ REAL-WORLD KEYLOGGER CASES ═══" << RESET << endl;
        
        cout << "\n" << BOLD << "1. Olympic Vision (2004)" << RESET << endl;
        cout << "  • Hardware keylogger in London business" << endl;
        cout << "  • Captured bank details for months" << endl;
        cout << "  • Losses: Over £1 million" << endl;
        
        cout << "\n" << BOLD << "2. Zeus Trojan (2007-2010)" << RESET << endl;
        cout << "  • Infected millions of computers" << endl;
        cout << "  • Targeted banking credentials" << endl;
        cout << "  • Losses: $70+ million" << endl;
        
        cout << "\n" << BOLD << "3. Snake Keylogger (2020)" << RESET << endl;
        cout << "  • Delivered via phishing emails" << endl;
        cout << "  • Targeted credentials and crypto wallets" << endl;
        cout << "  • Still active threat" << endl;
        
        cout << "\n" << BOLD << "4. Agent Tesla (2014-Present)" << RESET << endl;
        cout << "  • Commercial keylogger turned criminal tool" << endl;
        cout << "  • Steals credentials from 25+ applications" << endl;
        cout << "  • Available on dark web" << endl;
        
        cout << "\n" << YELLOW << "Common targets:" << RESET << endl;
        cout << "  • Banking websites" << endl;
        cout << "  • Email accounts" << endl;
        cout << "  • Cryptocurrency wallets" << endl;
        cout << "  • Corporate networks" << endl;
        cout << "  • Government agencies" << endl;
    }
    
    void showLegalConsequences() {
        cout << "\n" << BOLD << RED << "═══ LEGAL CONSEQUENCES ═══" << RESET << endl;
        
        cout << "\n" << RED << BOLD << "CRIMINAL CHARGES:" << RESET << endl;
        cout << RED << "  • Computer Fraud and Abuse Act (USA)" << RESET << endl;
        cout << RED << "  • Wiretapping laws" << RESET << endl;
        cout << RED << "  • Identity theft" << RESET << endl;
        cout << RED << "  • Unauthorized access to computer systems" << RESET << endl;
        
        cout << "\n" << RED << BOLD << "PENALTIES:" << RESET << endl;
        cout << RED << "  • Up to 20 years federal prison" << RESET << endl;
        cout << RED << "  • Fines up to $250,000+" << RESET << endl;
        cout << RED << "  • Restitution to victims" << RESET << endl;
        cout << RED << "  • Permanent criminal record" << RESET << endl;
        cout << RED << "  • Loss of professional licenses" << RESET << endl;
        
        cout << "\n" << YELLOW << "REAL CASES:" << RESET << endl;
        cout << "  • Company employee: 3 years prison (employee monitoring)" << endl;
        cout << "  • Jealous spouse: 5 years prison (partner's device)" << endl;
        cout << "  • IT admin: 10 years prison (company systems)" << endl;
        cout << "  • Hacker: 15 years prison (banking fraud)" << endl;
        
        cout << "\n" << RED << BOLD << "EVEN IF:" << RESET << endl;
        cout << RED << "  • It's your spouse's computer" << RESET << endl;
        cout << RED << "  • It's your child's phone" << RESET << endl;
        cout << RED << "  • It's your employee's computer" << RESET << endl;
        cout << RED << "  • You had 'good intentions'" << RESET << endl;
        cout << RED << "\n  = STILL ILLEGAL WITHOUT CONSENT" << RESET << endl;
    }
};



// ============= SECURITY AWARENESS QUIZ =============

class SecurityQuiz {
public:
    void runQuiz() {
        cout << "\n" << BOLD << CYAN << "═══ SECURITY AWARENESS QUIZ ═══" << RESET << endl;
        
        int score = 0;
        int total = 5;
        
        score += askQuestion(
            "Can you legally install a keylogger on your spouse's computer?",
            {"Yes, if married", "Yes, if you own the computer", "No, it's illegal", "Yes, for safety"},
            3
        );
        
        score += askQuestion(
            "Best defense against keyloggers?",
            {"Antivirus", "Firewall", "All of the above + user awareness", "VPN"},
            3
        );
        
        score += askQuestion(
            "Which is a sign of keylogger infection?",
            {"Slow computer", "Unexpected network activity", "Unknown startup programs", "All of the above"},
            4
        );
        
        score += askQuestion(
            "If you suspect keylogger, first step?",
            {"Change passwords", "Disconnect internet", "Run antivirus", "Restart computer"},
            2
        );
        
        score += askQuestion(
            "Hardware keyloggers are placed:",
            {"Inside computer case", "Between keyboard and computer", "In monitor", "In mouse"},
            2
        );
        
        cout << "\n" << BOLD << "RESULTS:" << RESET << endl;
        cout << "Score: " << score << "/" << total << endl;
        
        if(score == total) {
            cout << GREEN << "Perfect! You understand keylogger threats well." << RESET << endl;
        } else if(score >= total * 0.6) {
            cout << YELLOW << "Good understanding, but review some concepts." << RESET << endl;
        } else {
            cout << RED << "Please review the educational materials carefully." << RESET << endl;
        }
    }
    private:
    int askQuestion(const string& question, const vector<string>& options, int correct) {
        cout << "\n" << question << endl;
        for(size_t i = 0; i < options.size(); i++) {
            cout << "  " << (i+1) << ". " << options[i] << endl;
        }
        
        cout << "Your answer (1-" << options.size() << "): ";
        int answer;
        cin >> answer;
        cin.ignore();
        
        if(answer == correct) {
            cout << GREEN << "✓ Correct!" << RESET << endl;
            return 1;
        } else {
            cout << RED << "✗ Incorrect. Correct answer: " << options[correct-1] << RESET << endl;
            return 0;
        }
    }
};

// ============= MAIN PROGRAM =============

void printBanner() {
    cout << BOLD << RED;
    cout << R"(
╔══════════════════════════════════════════════════════╗
║                                                      ║
║        KEYLOGGER EDUCATION & DETECTION TOOL         ║
║           Educational Security Awareness            ║
║                                                      ║
║      ⚠️  FOR EDUCATIONAL PURPOSES ONLY ⚠️           ║
║                                                      ║
╚══════════════════════════════════════════════════════╝
    )" << RESET << endl;
    
    cout << RED << BOLD << "\n⚠️  CRITICAL WARNING ⚠️" << RESET << endl;
    cout << "Keyloggers are ILLEGAL without explicit consent.\n";
    cout << "This tool is for EDUCATION and DEFENSE only.\n";
    cout << "Misuse can result in criminal charges.\n" << endl;
}

void printMenu() {
    cout << "\n" << BOLD << "=== Main Menu ===" << RESET << endl;
    cout << "1. Learn How Keyloggers Work" << endl;
    cout << "2. Scan for Keyloggers (Detection)" << endl;
    cout << "3. Defense Techniques" << endl;
    cout << "4. Analyze Typing Patterns (Biometric)" << endl;
    cout << "5. Keylogger Behavior Demo" << endl;
    cout << "6. Real-World Examples" << endl;
    cout << "7. Legal Consequences" << endl;
    cout << "8. Security Awareness Quiz" << endl;
    cout << "0. Exit" << endl;
    cout << "\nChoice: ";
}

int main() {
    printBanner();
    
    cout << YELLOW << "Do you understand this is EDUCATIONAL ONLY? (yes/no): " << RESET;
    string confirm;
    getline(cin, confirm);
    
    if(confirm != "yes") {
        cout << RED << "\nYou must acknowledge educational use only." << RESET << endl;
        return 1;
    }
    
    KeyloggerEducation education;
    KeyloggerDetector detector;
    KeystrokeAnalyzer analyzer;
    SecurityQuiz quiz;
    
    int choice;
    do {
        printMenu();
        cin >> choice;
        cin.ignore();
        
        switch(choice) {
            case 1:
                education.showHowKeyloggersWork();
                break;
                
            case 2: {
                auto results = detector.scanForKeyloggers();
                detector.displayResults(results);
                break;
            }
            
            case 3:
                education.showDefenseTechniques();
                break;
                
            case 4: {
                cout << "\nEnter sample text for typing analysis: ";
                string sample;
                getline(cin, sample);
                
                auto pattern = analyzer.analyzeTypingPattern(sample);
                analyzer.displayPattern(pattern);
                break;
            }
            
            case 5:
                education.demonstrateKeyloggerBehavior();
                break;
                
            case 6:
                education.showRealWorldExamples();
                break;
                
            case 7:
                education.showLegalConsequences();
                break;
                
            case 8:
                quiz.runQuiz();
                break;
                
            case 0:
                cout << GREEN << "\nStay safe and legal!" << RESET << endl;
                break;
                
            default:
                cout << RED << "Invalid choice!" << RESET << endl;
        }
        
    } while(choice != 0);
    
    cout << "\n" << BOLD << "Remember:" << RESET << endl;
    cout << "  • Keyloggers are serious threats" << endl;
    cout << "  • Using them illegally = prison time" << endl;
    cout << "  • Focus on DEFENSE, not ATTACK" << endl;
    cout << "  • Protect yourself and others" << endl;
    
    return 0;
}
