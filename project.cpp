#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <limits>
#include <cstdlib>
#include <map>
#include <thread>
#include <chrono>
#include <vector>
#include <algorithm>
#include <cctype>
#include <windows.h>


using namespace std;
const string RED = "\033[1;31m";    
const string GREEN = "\033[1;32m";  
const string BLUE = "\033[1;34m";   
const string YELLOW = "\033[1;33m"; 
const string RESET = "\033[0m"; 
const string BLACK= "\033[0;30m";
const string MAGNETA= "\033[0;35m";
const string CYAN= "\033[0;36m";
const string WHITE= "\033[0;37m";


bool isNumber(const string& str) {
    for (char ch : str) {
        if (!isdigit(ch)) {
            return false;
        }
    }
    return true;
}

struct Doctor {
    string name;
    string specialty;
    int fee;
    int experience;
};    
// Define the structures for Patients, Doctors, and Diseases
struct Patient {
    string name;
    string gender;
    int age;
    string disease;
    int visitCount;
    vector<string> consultedDoctors;  // New field to store consulted doctors
};

map<string, Patient> patientDatabase;  // Store patient details

// Available diseases and doctors
map<string, vector<Doctor>> diseaseDoctorMap = {
    {"Blood Pressure", {
        {"Dr. Harron Tayyab ", "Cardiologist", 3500, 15},
        {"Dr. Sana Asgar ", "General Medicine", 2500, 10}
    }},
    {"Diabetes", {
        {"Dr. Mohammad Rizwan ", "Nutritionist", 2000, 12},
        {"Dr. Sayeda Tooba ", "Endocrinologist", 3200, 18}
    }},
    {"Typhoid", {
        {"Dr. Owais Hashmat ", "Infectious Diseases", 3000, 14},
        {"Dr. Ashfaq Ahmed ", "General Medicine", 2200, 8}
    }},
    {"Influenza", {
        {"Dr. Faisal Waseem ", "Pulmonologist", 3500, 15},
        {"Dr. Abdul Baqi ", "General Medicine", 2300, 7}
    }},
    {"Dementia", {
        {"Dr. Farhala Baloch (Baloch)", "Neurologist", 4000, 20},
        {"Dr. Kiran Habib (Syed)", "Psychiatrist", 3500, 16}
    }},
    {"Diarrhea", {
        {"Dr. Faisal Mehmood ", "Gastroenterologist", 2200, 10},
        {"Dr. Sonia Yaqoob ", "Pediatrician", 1800, 6}
    }},
    {"Alzheimer", {
        {"Dr. Farah Gul Khan ", "Neurologist", 3800, 18},
        {"Dr. Fahad Umar ", "Psychiatrist", 3300, 14}
    }},
    {"Asthma", {
        {"Dr. Ali Sadiq ", "Pulmonologist", 3300, 14},
        {"Dr. Asif Ali Imran ", "Allergist", 2800, 12}
    }},
    {"Cholera", {
        {"Dr. Ibrahim Ali Khan ", "Infectious Diseases", 3000, 15},
        {"Dr. Sana Khan", "Infectious Diseases", 2700, 10}
    }},
    {"Pneumonia", {
        {"Dr. Sara Katpar", "Pulmonologist", 3400, 13},
        {"Dr. Abdullah Hussain Mallah", "Pulmonologist", 3200, 10}
    }},
    {"Food Poisoning", {
        {"Dr. Ali Hussain", "Gastroenterologist", 2100, 9},
        {"Dr. Saboor Ali", "Gastroenterologist", 2300, 11}
    }},
    {"Tonsillitis", {
        {"Dr. Rizwana Mahar", "ENT Specialist", 2500, 10},
        {"Dr. Ahmed Qureshi", "ENT Specialist", 2700, 12}
    }},
    {"Anemia", {
        {"Dr. Dawood Arain", "Hematologist", 2700, 12},
        {"Dr. Usman YousifZai", "Hematologist", 2900, 15}
    }},
    {"High Cholesterol", {
        {"Dr. Zarar Khan", "Cardiologist", 3300, 18},
        {"Dr. Yousif Peeral", "Dietitian", 2200, 9}
    }},
    {"HypoCalcemia", {
        {"Dr. Alina Yousif", "Endocrinologist", 3100, 15},
        {"Dr. Yusra Shah", "Nutritionist", 2400, 10}
    }},
    {"TB", {
        {"Dr. Malik Hakro", "Pulmonologist", 3400, 16},
        {"Dr. Dua Malik", "Pulmonologist", 3100, 12}
    }},
    {"Arthritis", {
        {"Dr. Jawed Rajput", "Rheumatologist", 2800, 14},
        {"Dr. Amjad Pathan", "Orthopedic Surgeon", 3200, 16}
    }},
    {"Hepatitis A", {
        {"Dr. Abbas Shah ", "Hepatologist", 3300, 18},
        {"Dr. Awais Qureshi", "Hepatologist", 2800, 12}
    }},
    {"Hepatitis B", {
        {"Dr. Qadeer Kolachi", "Hepatologist", 3500, 20},
        {"Dr. Mushahid Khuhro", "Hepatologist", 3200, 16}
    }},
    {"Acne", {
        {"Dr. Abdul Rab Chachar", "Dermatologist", 2500, 10},
        {"Dr. Asma Rajput", "Dermatologist", 2200, 8}
    }},
    {"Pimple", {
        {"Dr. Mahnoor Bukhari", "Dermatologist", 2300, 7},
        {"Dr. Faiza Rajput", "Dermatologist", 2100, 6}
    }},
    {"Heat Stroke", {
        {"Dr. Saqlain Shah", "Emergency Medicine", 4000, 15},
        {"Dr. Mujeeb Awan", "General Medicine", 2900, 12}
    }},
    {"Cavity", {
        {"Dr. Qudoos Noonari", "Dentist", 1800, 5},
        {"Dr. Sadia Farooque", "Oral Surgeon", 2500, 10}
    }},
    {"Tooth Decay", {
        {"Dr. Malik Memon", "Dentist", 2100, 6},
        {"Dr. Mehdi Khuwaer", "Dentist", 2400, 9}
    }}
};
//vector<int> doctorExperience = {10, 8, 12, 4, 5}; // Years of experience
//vector<int> doctorFee = {1500, 1800, 2000, 3000, 4000};

// Helper function to display the current date


// Function to handle patient details input
void handlePatientDetails(Patient& patient) {

    cout << "Enter Gender: ";
    getline(cin, patient.gender);

    cout << "Enter Age: ";
    cin >> patient.age;
    cin.ignore();

}
void setColor(int color) {
    // 30-37 for text colors, 40-47 for background colors
    // Reset color after each output
    cout << "\033[" << color << "m";
}
void resetColor() {
    cout << "\033[0m";  // Reset to default terminal color
}
void delay(int milliseconds) {
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}
void handlePayment(double consultationFee) {
    string choice;
    bool validChoice = false;
    
    while (!validChoice) {
        setColor(34);  // Blue color for instructions
        cout << "Please choose a payment method to pay the consultation fee of " << consultationFee << " PKR:" << endl;
        setColor(32);  // Green color for options
        cout << "1. Bank Transfer" << endl;
        cout << "2. Cash" << endl;
        cout << "3. Mobile Payment (JazzCash, EasyPaisa)" << endl;
        cout << "4. ATM Transfer" << endl;
        cout << "5. Credit/Debit Card" << endl;
        
        resetColor();  // Reset color
        cout << "Enter your payment method choice: ";
        getline(cin, choice);  // Read user input as a string

        // Check if the input is numeric and within valid range
        if (!isNumber(choice) || stoi(choice) < 1 || stoi(choice) > 5) {
            setColor(31);  // Red for errors
            cout << "Invalid payment option. Please enter a number between 1 and 5." << endl;
            resetColor();
            delay(1000); // Delay for realism
        } else {
            validChoice = true;
        }
    }

    int paymentAmount;
    bool validAmount = false;

    while (!validAmount) {
        setColor(34);  // Blue color for instructions
        cout << "You selected option " << choice << ". Please enter the doctor consultation fee at the cash counter: ";
        cin >> paymentAmount;
        cin.ignore();  // Ignore the newline after number input

        if (cin.fail()) {  // Check if input is not a valid number
            setColor(31);  // Red color for error
            cout << "Invalid input. Please enter a valid number for the payment." << endl;
            cin.clear();  // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore the invalid input
            delay(1000); // Delay for realism
        } else if (paymentAmount != consultationFee) {
            setColor(31);  // Red color for error
            cout << "Entered fee does not match the required consultation fee. Please try again." << endl;
            resetColor();
            delay(1000); // Delay for realism
        } else {
            validAmount = true;
        }
    }

    // Handling different payment options based on user choice
    switch(stoi(choice)) {
        case 1:  // Bank Transfer
            {
                string bankName, branchCode, accountNumber;
                setColor(34);  // Blue for instructions
                cout << "Please select your bank: " << endl;
                setColor(32);  // Green for options
                cout << "1. HBL (Habib Bank Limited)" << endl;
                cout << "2. UBL (United Bank Limited)" << endl;
                cout << "3. MCB (Muslim Commercial Bank)" << endl;
                cout << "4. ABL (Askari Bank Limited)" << endl;
                cout << "5. Faysal Bank" << endl;
                resetColor();  // Reset color
                cout << "Enter your bank choice (1-5): ";
                int bankChoice;
                cin >> bankChoice;
                cin.ignore();  // Ignore the newline after number input

                // Validate the bank choice
                string selectedBank;
                switch (bankChoice) {
                    case 1: selectedBank = "HBL (Habib Bank Limited)"; break;
                    case 2: selectedBank = "UBL (United Bank Limited)"; break;
                    case 3: selectedBank = "MCB (Muslim Commercial Bank)"; break;
                    case 4: selectedBank = "ABL (Askari Bank Limited)"; break;
                    case 5: selectedBank = "Faysal Bank"; break;
                    default: 
                        setColor(31);  // Red color for error
                        cout << "Invalid bank choice." << endl;
                        resetColor();
                        return;
                }

                setColor(32);  // Green for success
                cout << "You selected: " << selectedBank << endl;
                resetColor();  // Reset color
                cout << "Enter the branch code (5 digits): ";
                getline(cin, branchCode);
                while (branchCode.length() != 5 || !isNumber(branchCode)) {
                    setColor(31);  // Red color for error
                    cout << "Invalid branch code. Please enter a valid 5-digit branch code: ";
                    getline(cin, branchCode);
                    resetColor();
                    delay(1000); // Delay for realism
                }

                cout << "Enter the account number (at least 10 digits): ";
                getline(cin, accountNumber);
                while (accountNumber.length() < 10 || !isNumber(accountNumber)) {
                    setColor(31);  // Red color for error
                    cout << "Invalid account number. Please enter a valid account number with at least 10 digits: ";
                    getline(cin, accountNumber);
                    resetColor();
                    delay(1000); // Delay for realism
                }
                setColor(32);  // Green for success
                cout << "Bank Transfer successful! Amount of " << paymentAmount << " PKR received.\n";
                resetColor();
                break;
            }
        case 2:  // Cash
            setColor(32);  // Green for success
            cout << "Cash payment of " << paymentAmount << " PKR received. Thank you for your payment.\n";
            resetColor();
            delay(1000); // Delay for realism
            break;
        case 3:  // Mobile Payment (JazzCash, EasyPaisa)
            {
                string phoneNumber;
                setColor(34);  // Blue for instructions
                cout << "Enter your phone number for mobile payment (JazzCash/EasyPaisa): ";
                getline(cin, phoneNumber);
                while (phoneNumber.length() != 11 || !isNumber(phoneNumber)) {
                    setColor(31);  // Red color for error
                    cout << "Invalid phone number. Please enter a valid 11-digit phone number: ";
                    getline(cin, phoneNumber);
                    resetColor();
                    delay(1000); // Delay for realism
                }
                setColor(32);  // Green for success
                cout << "Mobile payment successful! Amount of " << paymentAmount << " PKR received.\n";
                resetColor();
                break;
            }
        case 4:  // ATM Transfer
            {
                string atmCardNumber, pinCode;
                setColor(34);  // Blue for instructions
                cout << "Enter your ATM card number: ";
                getline(cin, atmCardNumber);
                while (atmCardNumber.length() < 16 || !isNumber(atmCardNumber)) {
                    setColor(31);  // Red color for error
                    cout << "Invalid ATM card number. Please enter a valid 16-digit card number: ";
                    getline(cin, atmCardNumber);
                    resetColor();
                    delay(1000); // Delay for realism
                }

                cout << "Enter your ATM PIN code: ";
                getline(cin, pinCode);
                while (pinCode.length() != 4 || !isNumber(pinCode)) {
                    setColor(31);  // Red color for error
                    cout << "Invalid PIN code. Please enter a valid 4-digit PIN code: ";
                    getline(cin, pinCode);
                    resetColor();
                    delay(1000); // Delay for realism
                }
                setColor(32);  // Green for success
                cout << "ATM transfer successful! Amount of " << paymentAmount << " PKR received.\n";
                resetColor();
                break;
            }
        case 5:  // Credit/Debit Card
            {
                string cardNumber, expiryDate, cvv;
                setColor(34);  // Blue for instructions
                cout << "Enter your credit/debit card number: ";
                getline(cin, cardNumber);
                while (cardNumber.length() != 16 || !isNumber(cardNumber)) {
                    setColor(31);  // Red color for error
                    cout << "Invalid card number. Please enter a valid 16-digit card number: ";
                    getline(cin, cardNumber);
                    resetColor();
                    delay(1000); // Delay for realism
                }

                cout << "Enter your card expiry date (MM/YY): ";
                getline(cin, expiryDate);
                while (expiryDate.length() != 5 || expiryDate[2] != '/' || !isNumber(expiryDate.substr(0, 2)) || !isNumber(expiryDate.substr(3, 2))) {
                    setColor(31);  // Red color for error
                    cout << "Invalid expiry date. Please enter a valid expiry date (MM/YY): ";
                    getline(cin, expiryDate);
                    resetColor();
                    delay(1000); // Delay for realism
                }

                cout << "Enter the CVV (3 digits): ";
                getline(cin, cvv);
                while (cvv.length() != 3 || !isNumber(cvv)) {
                    setColor(31);  // Red color for error
                    cout << "Invalid CVV. Please enter a valid 3-digit CVV: ";
                    getline(cin, cvv);
                    resetColor();
                    delay(1000); // Delay for realism
                }
                setColor(32);  // Green for success
                cout << "Credit/Debit Card payment successful! Amount of " << paymentAmount << " PKR received.\n";
                resetColor();
                break;
            }
        default:
            setColor(31);  // Red color for error
            cout << "Invalid payment option. Please try again.\n";
            resetColor();
            delay(1000); // Delay for realism
    }

    setColor(32);  // Green for success
    cout << "Payment of " << paymentAmount << " PKR has been received. Thank you for your payment." << endl;
    cout << "Processing payment of " << paymentAmount << " PKR..." << endl;
    delay(2000); // Simulating a longer processing time
    cout << "Payment successful! Proceeding with consultation...\n";
    resetColor();
}

void consultWithDiseases(string disease, const string& doctor, const string& patientName) {
map<string, vector<string>> relatedDiseases = {
    {"blood pressure", {"hypertension", "bp", "high blood pressure", "low blood pressure"}},
    {"diabetes", {"sugar", "blood sugar", "high sugar"}},
    {"influenza", {"flu", "seasonal flu", "influenza virus", "common flu"}},
    {"typhoid", {"enteric fever", "typhoid fever"}},
    {"dementia", {"cognitive decline", "memory loss", "alzheimer's"}},
    {"diarrhea", {"loose stool", "watery stool", "stomach upset"}},
    {"alzheimer", {"alzheimers", "memory loss", "cognitive impairment"}},
    {"asthma", {"wheezing", "shortness of breath", "breathing problems"}},
    {"cholera", {"severe diarrhea", "vomiting", "waterborne disease"}},
    {"pneumonia", {"lung infection", "chest infection", "bacterial pneumonia", "viral pneumonia"}},
    {"food poisoning", {"foodborne illness", "stomach infection", "contaminated food"}},
    {"tonsillitis", {"sore throat", "swollen tonsils", "throat infection"}},
    {"anemia", {"iron deficiency", "low hemoglobin", "fatigue", "low red blood cells"}},
    {"high cholesterol", {"cholesterol", "high lipid levels", "hyperlipidemia"}},
    {"hypocalcemia", {"low calcium", "calcium deficiency", "weak bones"}},
    {"arthritis", {"joint pain", "rheumatoid arthritis", "osteoarthritis", "inflammation of joints"}},
    {"hepatitis a", {"hepatitis A", "liver inflammation", "infectious hepatitis"}},
    {"hepatitis b", {"hepatitis B", "liver disease", "HBV"}},
    {"pimple", {"acne", "zit", "blemish", "skin pimple"}},
    {"heat stroke", {"heat exhaustion", "overheating", "sunstroke"}},
    {"cavity", {"tooth decay", "dental cavity", "tooth hole"}},
    {"acne", {"pimple", "blemishes", "skin breakout", "zit"}},
    {"tooth decay", {"cavity", "dental caries", "tooth rot", "dental infection"}},
    {"tuberculosis", {"tb", "pulmonary tuberculosis", "mycobacterium tuberculosis", "lung tb", "chronic cough", "active tb"}}
};
   bool exit = false; // Flag to control the loop
    while (!exit) {
        // Convert input disease to lowercase for case-insensitive comparison
        transform(disease.begin(), disease.end(), disease.begin(), ::tolower);

        // Check if the disease matches or is related
        bool recognized = false;
        for (const auto& entry : relatedDiseases) {
            if (disease == entry.first || find(entry.second.begin(), entry.second.end(), disease) != entry.second.end()) {
                disease = entry.first; // Normalize disease to the main name
                recognized = true;
                break;
            }
        }

        if (recognized){
		 
    if (disease == "blood pressure") {
    string response;
    bool hasSymptoms = false, hasIrregularMonitoring = false;
      cout << BLUE << doctor << ": What was your last recorded blood pressure reading?\n";  
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    this_thread::sleep_for(chrono::milliseconds(1500));
    cout << BLUE << doctor << ": Do you often experience symptoms such as headaches, dizziness, or fatigue? (Yes/No)\n"; 
    cout << CYAN << patientName << ": ";  cout << RESET;
    getline(cin, response);
    this_thread::sleep_for(chrono::milliseconds(1500));
    if (response == "Yes" || response == "yes") {hasSymptoms = true;}
    cout << BLUE << doctor << ": How frequently do you monitor your blood pressure? (Daily/Weekly/Rarely)\n";  
    cout << CYAN << patientName << ": ";  cout << RESET;
    getline(cin, response);
    this_thread::sleep_for(chrono::milliseconds(1500));
    if (response == "Rarely" || response == "rarely" || response == "Normally" || response == "normally") {hasIrregularMonitoring = true;}
    cout << BLUE << doctor << ": Have you noticed any swelling in your legs or ankles recently? (Yes/No)\n";  
    cout << CYAN << patientName << ": ";  cout << RESET;
    getline(cin, response);
    this_thread::sleep_for(chrono::milliseconds(1500));
    cout << BLUE << doctor << ": Do you have a family history of high blood pressure or heart disease? (Yes/No)\n";  
    cout << CYAN << patientName << ": ";  cout << RESET;
    getline(cin, response);
    this_thread::sleep_for(chrono::milliseconds(1500));
    cout << "\n" << BLUE << doctor << ": Based on your responses, here are the recommended medications and their timings for managing blood pressure:\n" << RESET;
    this_thread::sleep_for(chrono::milliseconds(2000));
    cout << GREEN << "1. Lisinopril: Take one tablet daily at 8:00 AM.\n" << RESET;
    this_thread::sleep_for(chrono::milliseconds(1500));
    cout << GREEN << "2. Amlodipine: Take one tablet daily at 7:00 AM.\n" << RESET;
    this_thread::sleep_for(chrono::milliseconds(1500));
    cout << GREEN << "3. Hydrochlorothiazide: Take one tablet daily at 8:00 AM.\n" << RESET;
    this_thread::sleep_for(chrono::milliseconds(1500));
    cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
    if (hasSymptoms) {
        cout << YELLOW << "    Monitor symptoms closely and seek immediate care if they worsen.\n" << RESET;}
    if (hasIrregularMonitoring) {
        cout << YELLOW << "    Establish a regular blood pressure monitoring schedule (daily or weekly).\n" << RESET;}
    if (!hasSymptoms && !hasIrregularMonitoring) {
        cout << YELLOW << "    Maintain your current routine but schedule regular health check-ups.\n" << RESET;}
    this_thread::sleep_for(chrono::milliseconds(1500));
    cout << "\n" << RED << doctor << ": Please follow these guidelines and medication timings for optimal blood pressure management.\n" << RESET;
    cout << "We wish you a healthy and balanced life ahead!\n";
    } else if (disease == "diabetes" || disease == "Diabetes") {
                // Diabetes consultation logic
                string response;
                bool hasFamilyHistory = false, checksBloodSugarRegularly = false, hasSymptoms = false;

                cout << BLUE << doctor << ": Do you have a family history of diabetes? (Yes/No)\n";
                cout << CYAN << patientName << ": "; cout << RESET;
                getline(cin, response);
                if (response == "Yes" || response == "yes") {
                    hasFamilyHistory = true;
                }

                cout << BLUE << doctor << ": How often do you check your blood sugar levels? (Daily/Weekly/Occasionally)\n";
                cout << CYAN << patientName << ": "; cout << RESET;
                getline(cin, response);
                if (response == "Daily" || response == "daily") {
                    checksBloodSugarRegularly = true;
                }

                cout << BLUE << doctor << ": Do you experience symptoms like frequent thirst, fatigue, or blurred vision? (Yes/No)\n";
                cout << CYAN << patientName << ": "; cout << RESET;
                getline(cin, response);
                if (response == "Yes" || response == "yes") {
                    hasSymptoms = true;
                }

                cout << "\n" << BLUE << doctor << ": Based on your responses, here are the recommended medications and their timings for managing your Diabetes:\n" << RESET;
                cout << GREEN << "1. Metformin (Oral Antidiabetic): Take at 8:00 AM, 2:00 PM, and 8:00 PM.\n" << RESET;
                cout << GREEN << "2. Insulin (Injection, if necessary): Inject at 7:00 AM before breakfast and 7:00 PM before dinner.\n" << RESET;
                cout << GREEN << "3. Glipizide (Sulfonylurea): Take at 7:00 AM with breakfast.\n" << RESET;

                cout << "\n" << YELLOW << doctor << ": Additional Advice:\n";
                if (hasFamilyHistory) {
                    cout << "    Family history of diabetes detected; monitor blood sugar closely.\n";
                }
                if (checksBloodSugarRegularly) {
                    cout << "    Good! Continue regular blood sugar monitoring.\n";
                }
                if (hasSymptoms) {
                    cout << "    The symptoms are common with diabetes; follow prescribed medication and maintain healthy habits.\n";
                }

	
    } else if (disease == "typhoid" || disease == "Typhoid") {
    string response;
    bool hasFever = false, hasAbdominalPain = false, consumedContaminatedWater = false;

    cout << "\n" << BLUE << doctor << ": Hello, " << patientName << ". Letâ€™s discuss your symptoms to better understand your condition.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(3)); // Thinking pause

    cout << BLUE << doctor << ": Have you recently experienced high fever that lasts for several days?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2)); // Natural pacing
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasFever = true;
    }

    cout << "\n" << BLUE << doctor << ": I see... Do you often feel abdominal pain or discomfort?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2)); // Reflective pause
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasAbdominalPain = true;
    }

    cout << "\n" << BLUE << doctor << ": Have you consumed untreated or contaminated water recently?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2)); // Thoughtful pause
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        consumedContaminatedWater = true;
    }

    cout << "\n" << BLUE << doctor << ": Based on your responses, here are the recommended medications and their timings for managing Typhoid:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2)); // Brief pause
    cout << GREEN << "1. Ciprofloxacin (Antibiotic)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2)); // Pacing for clarity
    cout << BLUE << doctor << ": Take Ciprofloxacin at 8:00 AM and 8:00 PM.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2)); // Pause before next medication
    cout << GREEN << "2. Azithromycin (Antibiotic)\n" << RESET;
    cout << BLUE << doctor << ": Take Azithromycin once daily at 10:00 AM.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2)); // Pause for final medication
    cout << GREEN << "3. Ceftriaxone (Antibiotic)\n" << RESET;
    cout << BLUE << doctor << ": Administer Ceftriaxone once daily at 6:00 AM via IV.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2)); // Emphasizing advice
    if (hasFever) {
        cout << YELLOW << "   â€¢ Your prolonged fever indicates an active infection. Follow the medication schedule strictly.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2)); // Reflective pause
    }
    if (hasAbdominalPain) {
        cout << YELLOW << "   â€¢ Abdominal pain is a common symptom of Typhoid. Stay hydrated and avoid spicy or heavy foods.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2)); // Thoughtful pause
    }
    if (consumedContaminatedWater) {
        cout << YELLOW << "   â€¢ Since you mentioned consuming untreated water, ensure you drink only clean, boiled, or filtered water.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2)); // Emphasis on prevention
    }

    cout << "\n" << BLUE << doctor << ": Please adhere to these guidelines and medication timings to recover quickly.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(3)); // Concluding pause
    cout << GREEN << "We wish you a speedy recovery and good health!\n" << RESET;
        
    } else if (disease == "influenza" || disease == "Influenza" || disease == "flu" || disease == "Flu") {
                // Influenza consultation logic
                string response;
                bool hasFluSymptoms = false, hasRespiratorySymptoms = false, closeContactWithFlu = false;

                cout << "\n" << doctor << ": Hello! Let's talk about your Influenza, " << patientName << ".\n";
                this_thread::sleep_for(chrono::seconds(3));

                cout << BLUE << doctor << ": Have you recently experienced symptoms such as fever, chills, or body aches?\n";
                cout << CYAN << patientName << ": "; cout << RESET;
                getline(cin, response);
                if (response == "Yes" || response == "yes") {
                    hasFluSymptoms = true;
                }

                cout << "\n" << BLUE << doctor << ": Do you have a cough, sore throat, or congestion?\n";
                this_thread::sleep_for(chrono::seconds(2));
                cout << CYAN << patientName << ": "; cout << RESET;
                getline(cin, response);
                if (response == "Yes" || response == "yes") {
                    hasRespiratorySymptoms = true;
                }

                cout << "\n" << BLUE << doctor << ": Have you been in close contact with someone diagnosed with the flu recently?\n";
                this_thread::sleep_for(chrono::seconds(2));
                cout << CYAN << patientName << ": "; cout << RESET;
                getline(cin, response);
                if (response == "Yes" || response == "yes") {
                    closeContactWithFlu = true;
                }

                cout << "\n" << BLUE << doctor << ": Based on your responses, here are the recommended medications and their timings for managing Influenza:\n";
                this_thread::sleep_for(chrono::seconds(2));
                cout << GREEN << "1. Oseltamivir (Antiviral)\n" << RESET;
                this_thread::sleep_for(chrono::seconds(2));
                cout << doctor << ": Take Oseltamivir twice daily at 9:00 AM and 9:00 PM.\n";

                this_thread::sleep_for(chrono::seconds(2));
                cout << GREEN << "2. Zanamivir (Antiviral)\n" << RESET;
                cout << doctor << ": Inhale Zanamivir twice daily at 10:00 AM and 10:00 PM.\n";

                this_thread::sleep_for(chrono::seconds(2));
                cout << GREEN << "3. Acetaminophen (Pain and Fever Relief)\n" << RESET;
                cout << doctor << ": Take Acetaminophen every 4-6 hours as needed, but no more than 4 times a day.\n";

                cout << "\n" << YELLOW << doctor << ": Additional Advice:\n" << RESET;
                if (hasFluSymptoms) {
                    cout << "   â€¢ Stay well-hydrated and rest as much as possible to recover faster.\n";
                }
                if (hasRespiratorySymptoms) {
                    cout << "   â€¢ Use a humidifier or steam inhalation to ease congestion and throat discomfort.\n";
                }
                if (closeContactWithFlu) {
                    cout << "   â€¢ Avoid close contact with others and wear a mask to prevent spreading the flu.\n";
                }

                cout << "\n" << doctor << ": Please follow these recommendations and take care of yourself.\n";
                this_thread::sleep_for(chrono::seconds(3));
                cout << GREEN << "We wish you a speedy recovery!\n" << RESET;
            
	    
     }else if (disease == "dementia" || disease == "Dementia") {
    string response;
    bool hasMemoryIssues = false, hasCommunicationIssues = false, hasMoodChanges = false;

    cout << "\n" << BLUE << doctor << ": Hello! Let's talk about your Dementia, " << patientName << ".\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you or someone close to you noticed memory problems or confusion that affect daily activities?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasMemoryIssues = true;
    }

    cout << "\n" << BLUE << doctor << ": Have you experienced difficulty with communication, such as forgetting words or repeating yourself?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasCommunicationIssues = true;
    }

    cout << "\n" << BLUE << doctor << ": Have you experienced changes in mood, behavior, or personality, such as becoming more irritable or withdrawn?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasMoodChanges = true;
    }

    cout << "\n" << BLUE << doctor << ": Based on your responses, here are the recommended medications and their timings for managing Dementia:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Donepezil (Cholinesterase Inhibitor)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Donepezil once daily at 8:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "2. Rivastigmine (Cholinesterase Inhibitor)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Rivastigmine twice daily at 8:00 AM and 8:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "3. Memantine (NMDA Receptor Antagonist)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Memantine once daily at 10:00 AM.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    if (hasMemoryIssues) {
        cout << YELLOW << "   â€¢ Use reminders, calendars, or notes to help with daily activities.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasCommunicationIssues) {
        cout << YELLOW << "   â€¢ Practice patience during conversations and use simple language to ease communication.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasMoodChanges) {
        cout << YELLOW << "   â€¢ Engage in calming activities and consider routines to improve mood and behavior.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }

    cout << "\n" << BLUE << doctor << ": Please follow these instructions and stick to the medication schedule.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << GREEN << "We are here to support you. Take care!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
		}
    
     else if (disease == "alzheimer" || disease == "Alzheimer") {
    string response;
    bool hasMemoryLoss = false, hasTaskDifficulty = false, hasConfusion = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's talk about your Alzheimer's symptoms.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you experienced frequent memory loss, such as forgetting recent events or conversations?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasMemoryLoss = true;
    }

    cout << "\n" << BLUE << doctor << ": Do you have difficulty completing familiar tasks, such as cooking or managing finances?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasTaskDifficulty = true;
    }

    cout << "\n" << BLUE << doctor << ": Have you noticed confusion about time or place, such as forgetting where you are or how you got there?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasConfusion = true;
    }

    cout << "\n" << BLUE << doctor << ": Based on your responses, here are your prescribed medications and their timings for Alzheimer's:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Donepezil (Cholinesterase Inhibitor)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Donepezil once daily at 8:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "2. Rivastigmine (Cholinesterase Inhibitor)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Rivastigmine twice daily at 8:00 AM and 8:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "3. Memantine (NMDA Receptor Antagonist)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Memantine once daily at 10:00 AM.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    if (hasMemoryLoss) {
        cout << YELLOW << "   â€¢ Use reminders, calendars, or notes to help with daily activities.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasTaskDifficulty) {
        cout << YELLOW << "   â€¢ Consider simplifying tasks and breaking them down into smaller steps.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasConfusion) {
        cout << YELLOW << "   â€¢ Establish a regular routine to reduce confusion.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }

    cout << "\n" << BLUE << doctor << ": Please follow these timings and guidelines to help slow the progression of Alzheimer's symptoms.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << GREEN << "We are here to support you. Take care!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
}
    
     else if (disease == "asthma" || disease == "Asthma") {
    string response;
        bool hasShortnessOfBreath = false, hasPersistentCough = false, hasWheezing = false;

        cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's discuss your asthma symptoms.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));

        cout << BLUE << doctor << ": Have you experienced shortness of breath, especially during physical activity or at night?\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << CYAN << patientName << ": "; cout << RESET;
        getline(cin, response);
        if (response == "Yes" || response == "yes") {
            hasShortnessOfBreath = true;
        }

        cout << "\n" << BLUE << doctor << ": Do you have a persistent cough, particularly when exposed to cold air, exercise, or allergens?\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << CYAN << patientName << ": "; cout << RESET;
        getline(cin, response);
        if (response == "Yes" || response == "yes") {
            hasPersistentCough = true;
        }

        cout << "\n" << BLUE << doctor << ": Do you often wheeze or hear a whistling sound when you breathe?\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << CYAN << patientName << ": "; cout << RESET;
        getline(cin, response);
        if (response == "Yes" || response == "yes") {
            hasWheezing = true;
        }

        cout << "\n" << BLUE << doctor << ": Based on your responses, here are your prescribed medications and their timings for Asthma management:\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));

        cout << GREEN << "1. Albuterol (Short-acting Beta Agonist - SABA)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << BLUE << doctor << ": Use Albuterol inhaler as needed, up to 4 times a day, at 7:00 AM, 12:00 PM, 5:00 PM, and 10:00 PM.\n" << RESET;

        cout << "\n" << GREEN << "2. Fluticasone (Inhaled Corticosteroid)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << BLUE << doctor << ": Inhale Fluticasone once daily at 7:00 AM.\n" << RESET;

        cout << "\n" << GREEN << "3. Montelukast (Leukotriene Receptor Antagonist)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << BLUE << doctor << ": Take Montelukast once daily in the evening at 8:00 PM.\n" << RESET;

        cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        if (hasShortnessOfBreath) {
            cout << YELLOW << "   â€¢ Avoid triggers like allergens and cold air. Carry your inhaler when engaging in physical activity.\n" << RESET;
            this_thread::sleep_for(chrono::seconds(2));
        }
        if (hasPersistentCough) {
            cout << YELLOW << "   â€¢ Ensure you avoid allergens and other irritants that could trigger coughing.\n" << RESET;
            this_thread::sleep_for(chrono::seconds(2));
        }
        if (hasWheezing) {
            cout << YELLOW << "   â€¢ Monitor your breathing regularly. If wheezing persists, contact your healthcare provider.\n" << RESET;
            this_thread::sleep_for(chrono::seconds(2));
        }

        cout << "\n" << BLUE << doctor << ": Please follow these timings and guidelines to effectively manage your asthma.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << GREEN << "We are here to support you. Take care!\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    } 
    else if (disease == "cholera" || disease == "Cholera") {
        string response;
        bool hasSevereDiarrhea = false, hasVomitingOrDehydration = false, consumedUnsafeWaterOrFood = false;
        
        cout << "\n" << doctor << ": Hello " << patientName << ", let's discuss your symptoms related to Cholera.\n";
        this_thread::sleep_for(chrono::seconds(2));
        
        cout << doctor << ": Have you recently experienced severe watery diarrhea that began suddenly?\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << patientName << ": ";
        getline(cin, response);
        if (response == "Yes" || response == "yes") {
            hasSevereDiarrhea = true;
        }

        cout << "\n" << doctor << ": Do you have symptoms such as vomiting and dehydration, including dry mouth or excessive thirst?\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << patientName << ": ";
        getline(cin, response);
        if (response == "Yes" || response == "yes") {
            hasVomitingOrDehydration = true;
        }

        cout << "\n" << doctor << ": Have you consumed untreated or contaminated water, or eaten food from an unsafe source recently?\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << patientName << ": ";
        getline(cin, response);
        if (response == "Yes" || response == "yes") {
            consumedUnsafeWaterOrFood = true;
        }

        cout << "\n" << doctor << ": Based on your responses, here are your prescribed medications and their timings for Cholera:\n";
        this_thread::sleep_for(chrono::seconds(2));
        
        cout << "1. Oral Rehydration Solution (ORS)\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Drink 1 liter of ORS every hour until you are rehydrated, and continue to drink small amounts regularly.\n";
        
        cout << "\n2. Doxycycline (Antibiotic)\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Take Doxycycline once daily at 8:00 AM for 3 days.\n";
        
        cout << "\n3. Zinc supplements\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Take Zinc supplements at 12:00 PM for 10 days.\n";
        
        cout << "\n" << doctor << ": Additional Advice:\n";
        this_thread::sleep_for(chrono::seconds(2));
        if (hasSevereDiarrhea) {
            cout << "   â€¢ Drink fluids frequently to prevent dehydration. Monitor for signs of worsening diarrhea.\n";
            this_thread::sleep_for(chrono::seconds(2));
        }
        if (hasVomitingOrDehydration) {
            cout << "   â€¢ Rehydrate frequently. If symptoms worsen, seek immediate medical attention.\n";
            this_thread::sleep_for(chrono::seconds(2));
        }
        if (consumedUnsafeWaterOrFood) {
            cout << "   â€¢ Avoid consuming untreated or contaminated food and water. Ensure proper hygiene.\n";
            this_thread::sleep_for(chrono::seconds(2));
        }
        cout << "\n" << doctor << ": Stick to these timings and stay hydrated to recover quickly.\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << "Consultation completed. We wish you a speedy recovery!\n";}
    
     else if (disease == "pneumonia" || disease == "Pneumonia") {
     string response;
    bool hasPersistentCough = false, hasBreathingIssues = false, hasFeverAndFatigue = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's discuss your symptoms related to Pneumonia.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you experienced a persistent cough, possibly with phlegm or blood?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasPersistentCough = true;
    }

    cout << "\n" << BLUE << doctor << ": Do you have symptoms such as shortness of breath, chest pain, or difficulty breathing?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasBreathingIssues = true;
    }

    cout << "\n" << BLUE << doctor << ": Have you recently had a fever, chills, or fatigue along with any respiratory symptoms?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasFeverAndFatigue = true;
    }

    cout << "\n" << BLUE << doctor << ": Based on your responses, here are your prescribed medications and their timings for Pneumonia:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Amoxicillin (Antibiotic)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Amoxicillin three times a day at 8:00 AM, 2:00 PM, and 8:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "2. Azithromycin (Antibiotic)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Azithromycin once daily at 10:00 AM.\n" << RESET;

    cout << "\n" << GREEN << "3. Acetaminophen (Pain and Fever Relief)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Acetaminophen every 4-6 hours as needed for fever or pain, but no more than 4 times a day.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    if (hasPersistentCough) {
        cout << YELLOW << "   â€¢ Drink warm fluids and try to rest your throat. Monitor if symptoms worsen.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasBreathingIssues) {
        cout << YELLOW << "   â€¢ Make sure to monitor your breathing. If shortness of breath becomes severe, seek medical attention.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasFeverAndFatigue) {
        cout << YELLOW << "   â€¢ Rest well and stay hydrated. Use Acetaminophen as needed to manage fever and discomfort.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    cout << "\n" << BLUE << doctor << ": Please follow these timings carefully to manage your pneumonia symptoms effectively.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
}
    
     else if (disease == "food poisoning" || disease == "Food Poisoning" || disease == "foodpoisoning") {
  string response;
    bool hasNauseaOrVomiting = false, hasDiarrheaCrampsBloating = false, consumedSuspiciousFood = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's talk about your Food Poisoning symptoms.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you recently experienced nausea or vomiting after eating?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasNauseaOrVomiting = true;
    }

    cout << "\n" << BLUE << doctor << ": Have you had diarrhea, stomach cramps, or bloating after consuming any food or drink?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasDiarrheaCrampsBloating = true;
    }

    cout << "\n" << BLUE << doctor << ": Did you consume any undercooked, expired, or suspicious food or drink recently?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        consumedSuspiciousFood = true;
    }

    cout << "\n" << BLUE << doctor << ": Based on your responses, here are your prescribed medications and their timings for Food Poisoning:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Loperamide (Imodium, Anti-diarrheal)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Loperamide 2 mg after the first loose stool, then 1 mg after each subsequent stool, up to 8 mg per day.\n" << RESET;

    cout << "\n" << GREEN << "2. Ciprofloxacin (Antibiotic)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Ciprofloxacin twice daily at 8:00 AM and 8:00 PM for 5 days.\n" << RESET;

    cout << "\n" << GREEN << "3. Oral Rehydration Solution (ORS)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Drink 1 liter of ORS every hour until rehydrated, and continue drinking small amounts regularly.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    if (hasNauseaOrVomiting) {
        cout << YELLOW << "   â€¢ Take small sips of water and avoid large meals to help with nausea.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasDiarrheaCrampsBloating) {
        cout << YELLOW << "   â€¢ Try to avoid spicy or fatty foods until your symptoms subside.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (consumedSuspiciousFood) {
        cout << YELLOW << "   â€¢ Monitor your symptoms carefully and avoid any risky foods in the future.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }

    cout << "\n" << BLUE << doctor << ": Please follow these timings and recommendations to recover quickly.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
				}
     else if (disease == "tonsillitis" || disease == "Tonsillitis") {
   string response;
    bool hasPersistentCough = false, hasBreathingIssues = false, hasFeverAndFatigue = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's discuss your symptoms related to Pneumonia.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you experienced a persistent cough, possibly with phlegm or blood?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasPersistentCough = true;
    }

    cout << "\n" << BLUE << doctor << ": Do you have symptoms such as shortness of breath, chest pain, or difficulty breathing?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasBreathingIssues = true;
    }

    cout << "\n" << BLUE << doctor << ": Have you recently had a fever, chills, or fatigue along with any respiratory symptoms?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") {
        hasFeverAndFatigue = true;
    }

    cout << "\n" << BLUE << doctor << ": Based on your responses, here are your prescribed medications and their timings for Pneumonia:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Amoxicillin (Antibiotic)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Amoxicillin three times a day at 8:00 AM, 2:00 PM, and 8:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "2. Azithromycin (Antibiotic)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Azithromycin once daily at 10:00 AM.\n" << RESET;

    cout << "\n" << GREEN << "3. Acetaminophen (Pain and Fever Relief)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Acetaminophen every 4-6 hours as needed for fever or pain, but no more than 4 times a day.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    if (hasPersistentCough) {
        cout << YELLOW << "   â€¢ Drink warm fluids and try to rest your throat. Monitor if symptoms worsen.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasBreathingIssues) {
        cout << YELLOW << "   â€¢ Make sure to monitor your breathing. If shortness of breath becomes severe, seek medical attention.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasFeverAndFatigue) {
        cout << YELLOW << "   â€¢ Rest well and stay hydrated. Use Acetaminophen as needed to manage fever and discomfort.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }

    cout << "\n" << BLUE << doctor << ": Please follow these timings carefully to manage your pneumonia symptoms effectively.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
						
   }  else if (disease == "anemia" || disease == "Anemia") {
    string response;
    bool hasFatigue = false, hasDizziness = false, hasPaleSkin = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's discuss your Iron Deficiency Anemia symptoms.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you experienced unusual fatigue or weakness, even with minimal physical activity?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasFatigue = true; }

    cout << "\n" << BLUE << doctor << ": Do you often feel dizzy, lightheaded, or short of breath, especially when standing up or during exercise?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasDizziness = true; }

    cout << "\n" << BLUE << doctor << ": Have you noticed pale skin, especially in your face or the inside of your eyelids? (Yes/No)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasPaleSkin = true; }

    cout << "\n" << BLUE << doctor << ": Based on your symptoms, here are your prescribed medications and their timings for Iron Deficiency Anemia:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Ferrous Sulfate (Iron supplement)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Ferrous Sulfate twice daily at 8:00 AM and 8:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "2. Folic Acid (Vitamin B9)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Folic Acid once daily at 9:00 AM.\n" << RESET;

    cout << "\n" << GREEN << "3. Vitamin B12 (Oral supplement)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Vitamin B12 once daily at 10:00 AM.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Follow these timings to effectively replenish iron levels and improve your hemoglobin.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
								
    
    } else if (disease == "high cholesterol" || disease == "High Cholesterol") {
   string response;
    bool hasNauseaOrVomiting = false, hasDiarrheaCrampsBloating = false, consumedSuspiciousFood = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's talk about your Food Poisoning symptoms.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you recently experienced nausea or vomiting after eating?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasNauseaOrVomiting = true; }

    cout << "\n" << BLUE << doctor << ": Have you had diarrhea, stomach cramps, or bloating after consuming any food or drink?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasDiarrheaCrampsBloating = true; }

    cout << "\n" << BLUE << doctor << ": Did you consume any undercooked, expired, or suspicious food or drink recently?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { consumedSuspiciousFood = true; }

    cout << "\n" << BLUE << doctor << ": Based on your responses, here are your prescribed medications and their timings for Food Poisoning:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Loperamide (Imodium, Anti-diarrheal)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Loperamide 2 mg after the first loose stool, then 1 mg after each subsequent stool, up to 8 mg per day.\n" << RESET;

    cout << "\n" << GREEN << "2. Ciprofloxacin (Antibiotic)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Ciprofloxacin twice daily at 8:00 AM and 8:00 PM for 5 days.\n" << RESET;

    cout << "\n" << GREEN << "3. Oral Rehydration Solution (ORS)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Drink 1 liter of ORS every hour until rehydrated, and continue drinking small amounts regularly.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Additional Advice:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    if (hasNauseaOrVomiting) {
        cout << "   â€¢ Take small sips of water and avoid large meals to help with nausea.\n";
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (hasDiarrheaCrampsBloating) {
        cout << "   â€¢ Try to avoid spicy or fatty foods until your symptoms subside.\n";
        this_thread::sleep_for(chrono::seconds(2));
    }
    if (consumedSuspiciousFood) {
        cout << "   â€¢ Monitor your symptoms carefully and avoid any risky foods in the future.\n";
        this_thread::sleep_for(chrono::seconds(2));
    }

    cout << "\n" << BLUE << doctor << ": Please follow these timings and recommendations to recover quickly.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
				}
     else if (disease == "cavities" || disease == "Cavities") {
    string response;
    bool hasToothPain = false, hasVisibleHoles = false, hasBadBreath = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's discuss your Cavities symptoms.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you experienced tooth pain, especially when eating something sweet, cold, or hot?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasToothPain = true; }

    cout << "\n" << BLUE << doctor << ": Do you notice visible holes, dark spots, or damage on any of your teeth?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasVisibleHoles = true; }

    cout << "\n" << BLUE << doctor << ": Have you had bad breath, a bad taste in your mouth, or gum bleeding along with tooth pain?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasBadBreath = true; }

    cout << "\n" << BLUE << doctor << ": Based on your symptoms, here are your prescribed medications and their timings for Cavities:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Fluoride Gel (Topical Treatment)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Apply Fluoride Gel once daily at 7:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "2. Pain Relievers (Ibuprofen or Acetaminophen)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Ibuprofen every 6 hours for pain relief, as needed.\n" << RESET;

    cout << "\n" << GREEN << "3. Desensitizing Toothpaste\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Use the desensitizing toothpaste twice daily at 7:00 AM and 7:00 PM.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Follow these timings to relieve pain and promote healing of the cavities.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
        			}
     else if (disease == "tooth decay" || disease == "Tooth Decay") {
    string response;
    bool hasToothSensitivity = false, hasDiscoloration = false, hasBadBreath = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's discuss your Tooth Decay symptoms.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you noticed any sensitivity or pain in your teeth when consuming hot, cold, or sweet foods or drinks?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasToothSensitivity = true; }

    cout << "\n" << BLUE << doctor << ": Do you see any discoloration or dark spots on your teeth that werenâ€™t there before?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasDiscoloration = true; }

    cout << "\n" << BLUE << doctor << ": Have you experienced bad breath or an unpleasant taste in your mouth, especially after eating?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasBadBreath = true; }

    cout << "\n" << BLUE << doctor << ": Based on your symptoms, here are your prescribed medications and their timings for Tooth Decay:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Fluoride Gel (Toothpaste)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Apply Fluoride Gel after brushing twice daily at 7:00 AM and 7:00 PM.\n" << RESET;

    cout << "\n" << GREEN << "2. Pain Relievers (Ibuprofen or Acetaminophen)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Ibuprofen every 6 hours as needed for tooth pain, up to a maximum of 1200 mg per day.\n" << RESET;

    cout << "\n" << GREEN << "3. Antiseptic Mouthwash (Chlorhexidine)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Rinse with Chlorhexidine mouthwash twice daily at 9:00 AM and 9:00 PM.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Follow these timings to manage pain and prevent further decay.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
										}
        
     else if (disease == "heat stroke" || disease == "Heat Stroke") {
			string response;
	bool hasHighTemperature = false, hasConfusion = false, hasNausea = false;
	cout << "\n" << doctor << ": Hello " << patientName << ", let's discuss your Heat Stroke symptoms.\n";
	this_thread::sleep_for(chrono::seconds(2));
	cout<<YELLOW << doctor << ": Have you experienced high body temperature (above 103Â°F or 39.4Â°C), especially after prolonged exposure to heat?\n"<<RESET;
	this_thread::sleep_for(chrono::seconds(2));
	cout<<CYAN << patientName << ": ";
	getline(cin, response);
		if (response == "Yes" || response == "yes") {hasHighTemperature = true;}
	cout << "\n"<<YELLOW << doctor << ": Do you feel confused, dizzy, or have trouble concentrating, especially in hot environments?\n"<<RESET;
	this_thread::sleep_for(chrono::seconds(2));
	cout<<CYAN << patientName << ": ";
	getline(cin, response);
		if (response == "Yes" || response == "yes") {hasConfusion = true;}
	cout<<YELLOW << "\n" << doctor << ": Have you noticed symptoms such as nausea, rapid heartbeat, or hot, dry skin without sweating?\n"<<RESET;
	this_thread::sleep_for(chrono::seconds(2));
	cout<<CYAN << patientName << ": ";
	getline(cin, response);
		if (response == "Yes" || response == "yes") {hasNausea = true;}
	cout << "\n" << doctor << ": Based on your symptoms, here are your prescribed treatments and their timings for Heat Stroke:\n"<<RESET;
	this_thread::sleep_for(chrono::seconds(2));
	cout<< GREEN << "1. Cool Fluids (Electrolyte Solutions)\n"<<RESET;
	this_thread::sleep_for(chrono::seconds(2));
	cout<< CYAN << doctor << ": Drink cool fluids with electrolytes every 15-20 minutes until fully rehydrated.\n"<<RESET;
	cout << GREEN<< "\n2. Acetaminophen (Fever Reducer)\n"<<RESET;
	this_thread::sleep_for(chrono::seconds(2));
	cout<<CYAN << doctor << ": Take Acetaminophen every 4-6 hours to reduce fever, up to a maximum of 4 doses per day.\n"<<RESET;
	cout<<GREEN << "\n3. Intravenous (IV) Fluids\n"<<RESET;
	this_thread::sleep_for(chrono::seconds(2));
	cout<<CYAN << doctor << ": Receive IV fluids in the hospital as needed, with guidance from the medical team.\n"<<RESET;
	cout<<YELLOW << "\n" << doctor << ": Follow these timings for optimal recovery from Heat Stroke.\n"<<RESET;
	this_thread::sleep_for(chrono::seconds(2));
	cout << "Consultation completed. We wish you a speedy recovery!\n";
									}
        
     else if (disease == "acne" || disease == "Acne") {	
    string response;
    bool hasPimples = false, hasRedness = false, hasStressChanges = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's discuss your Acne symptoms.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Do you often experience pimples, blackheads, or whiteheads on your face, neck, or back?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasPimples = true; }

    cout << "\n" << BLUE << doctor << ": Have you noticed any redness, swelling, or pain around your acne?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasRedness = true; }

    cout << "\n" << BLUE << doctor << ": Have you recently experienced increased stress, changes in diet, or hormonal fluctuations?\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasStressChanges = true; }

    cout << "\n" << BLUE << doctor << ": Based on your symptoms, here are your prescribed medications and their timings for Acne:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Benzoyl Peroxide (Topical Treatment)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Apply Benzoyl Peroxide twice daily at 7:00 AM and 9:00 PM after washing your face.\n" << RESET;

    cout << "\n" << GREEN << "2. Clindamycin (Topical Antibiotic)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Apply Clindamycin once daily at 8:00 PM after cleansing the skin.\n" << RESET;

    cout << "\n" << GREEN << "3. Oral Antibiotics (Doxycycline)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Doxycycline twice a day at 12:00 PM and 10:00 PM.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Follow these timings for optimal treatment of your acne.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
								}
     else if (disease == "pimples" || disease == "Pimples") {
  string response;
    bool hasPusBumps = false, frequentBreakouts = false, inflammation = false;

    cout << "\n" << BLUE << doctor << ": Hello " << patientName << ", let's discuss your pimples.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << BLUE << doctor << ": Have you recently developed any small, red, or pus-filled bumps on your skin, especially on your face or neck? (Yes/No)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { hasPusBumps = true; }

    cout << "\n" << BLUE << doctor << ": Do you experience frequent breakouts, especially after touching your face or using certain skincare products? (Yes/No)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { frequentBreakouts = true; }

    cout << "\n" << BLUE << doctor << ": Have you noticed any inflammation, tenderness, or scarring around the pimples? (Yes/No)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << CYAN << patientName << ": "; cout << RESET;
    getline(cin, response);
    if (response == "Yes" || response == "yes") { inflammation = true; }

    cout << "\n" << BLUE << doctor << ": For Pimples, here are your prescribed medications with their timings:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    if (hasPusBumps) {
        cout << GREEN << "1. Clindamycin Gel (Topical Antibiotic)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << BLUE << doctor << ": Apply Clindamycin gel to affected areas twice daily at 7:00 AM and 7:00 PM.\n" << RESET;
    }

    if (frequentBreakouts) {
        cout << "\n" << GREEN << "2. Tea Tree Oil Solution\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << BLUE << doctor << ": Apply Tea Tree Oil solution directly on breakouts once daily at 9:00 PM.\n" << RESET;
    }

    if (inflammation) {
        cout << "\n" << GREEN << "3. Hydrocortisone Cream\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << BLUE << doctor << ": Apply a small amount of Hydrocortisone cream to inflamed areas once daily at 8:00 AM.\n" << RESET;
        cout << "\n" << GREEN << "4. Oral Antibiotics (Doxycycline)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << BLUE << doctor << ": Take one Doxycycline tablet daily after lunch at 1:00 PM.\n" << RESET;
    }

    if (!hasPusBumps && !frequentBreakouts && !inflammation) {
        cout << "\n" << YELLOW << "â€¢ No specific medication is required based on your responses.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << BLUE << doctor << ": Maintain a clean skincare routine and avoid oily products.\n" << RESET;
    }

    cout << "\n" << BLUE << "Follow these timings for effective treatment of pimples.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    
    cout << "\n" << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
								}
     else if (disease == "hepatitisb" || disease == "hepatitis b" || disease == "Hepatitis B") {
    string response;

    cout << "\n" << BLUE<<doctor << "1. Have you experienced symptoms such as fatigue, nausea, abdominal pain, or loss of appetite?\n" << RESET;
    cout << CYAN<<patientName << ": "; cout << RESET;
    getline(cin, response);
    cin.ignore();

    cout << "\n" << BLUE<<doctor << "2. Have you noticed yellowing of your skin or eyes (jaundice)?\n" << RESET;
    cout << CYAN<<patientName << " : "; cout << RESET;
    getline(cin, response);
    cin.ignore();

    cout << "\n" << BLUE<<doctor << "3. Have you had shared needles, or been in contact with someone who has Hepatitis B?\n" << RESET;
    cout << CYAN<<patientName << " : "; cout << RESET;
    getline(cin, response);
    cin.ignore();

    cout << "\n" << BLUE << doctor << ": For Hepatitis B, here are your prescribed medications with their timings:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Tenofovir (Antiviral)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Tenofovir once daily at 8:00 AM.\n" << RESET;

    cout << "\n" << GREEN << "2. Entecavir (Antiviral)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Entecavir once daily at 8:00 AM.\n" << RESET;

    cout << "\n" << GREEN << "3. Lamivudine (Antiviral)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << BLUE << doctor << ": Take Lamivudine twice daily at 8:00 AM and 8:00 PM.\n" << RESET;

    cout << "\n" << BLUE << doctor << ": Follow these timings to help manage Hepatitis B and prevent liver damage.\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << "\n" << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
	}
     else if (disease == "hepatitisa" || disease == "Hepatitis A" || disease == "hepatitis a") {
        string response;
        cout << "\n" << BLUE<<doctor<<" :" << "1. Have you experienced symptoms such as fatigue, nausea, or loss of appetite?\n" << RESET;
        cout << CYAN<<patientName << " : "; cout << RESET;
        getline(cin, response);
        cin.ignore();

        cout << "\n" << BLUE<<doctor<<" :" << "2. Have you noticed yellowing of your skin or the whites of your eyes (jaundice)?\n" << RESET;
        cout << CYAN<<patientName << " : "; cout << RESET;
        getline(cin, response);
        cin.ignore();

        cout << "\n" << BLUE<<doctor<<" :" << "3. Have you recently consumed food or water from an unsafe source or been in contact with someone who has Hepatitis A?\n" << RESET;
        cout << CYAN<<patientName << " : "; cout << RESET;
        getline(cin, response);
        cin.ignore();

        cout << "\n" << BLUE << doctor << ": For Hepatitis A, here are your prescribed medications with their timings:\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));

        cout << GREEN << "1. Rest and Hydration\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Ensure plenty of rest and drink fluids regularly to stay hydrated.\n";

        cout << "\n" << GREEN << "2. Antiemetics (Ondansetron or Metoclopramide)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Take Ondansetron or Metoclopramide every 8 hours for nausea or vomiting, as needed.\n";

        cout << "\n" << GREEN << "3. Liver Support (Silymarin or Milk Thistle)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Take Milk Thistle once daily at 10:00 AM.\n";

        cout << "\n" << doctor<< ": Follow these instructions for managing the symptoms and supporting liver recovery.\n";
        this_thread::sleep_for(chrono::seconds(2));

        cout << "\n" << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
    }
    else if (disease == "tb" || disease == "tuberculosis" || disease == "TB" || disease == "TuberCulosis") {
        string response;
        cout << "\n" << BLUE<<doctor<<" :" << "1. Have you experienced a persistent cough that lasts for more than 3 weeks, sometimes with blood or phlegm?\n" << RESET;
        cout << CYAN<<patientName << " : "; cout << RESET;
        getline(cin, response); cin.ignore();

        cout << "\n" << BLUE<<doctor<<" :" << "2. Do you often feel fatigued, weak, or lose weight without trying?\n" << RESET;
        cout << CYAN<<patientName << " : "; cout << RESET;
        getline(cin, response); cin.ignore();

        cout << "\n" << BLUE<<doctor<<" :" << "3. Have you had night sweats, chills, or a fever, especially in the evening?\n" << RESET;
        cout << CYAN<<patientName << " : "; cout << RESET;
        getline(cin, response); cin.ignore();
        cout << "\n" << BLUE << doctor << ": For Tuberculosis, here are your prescribed medications with their timings:\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << GREEN << "1. Isoniazid (Antitubercular)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Take Isoniazid once daily at 8:00 AM.\n";
        cout << "\n" << GREEN << "2. Rifampin (Antitubercular)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Take Rifampin once daily at 8:00 AM.\n";
        cout << "\n" << GREEN << "3. Pyrazinamide (Antitubercular)\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        cout << doctor << ": Take Pyrazinamide once daily at 8:00 AM.\n";
        cout << "\n" << doctor << ": Ensure you follow these timings to effectively treat Tuberculosis.\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << "\n" << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
	}else if (disease == "arthritis" || disease == "Arthritis") {
 string response;

    cout << "\n" << BLUE<<doctor <<" :"<< "1. Have you experienced joint pain, stiffness, or swelling, especially in the morning or after periods of inactivity?\n" << RESET;
    cout << CYAN<<patientName << " : "; cout << RESET;
    getline(cin, response); cin.ignore();

    cout << "\n" << BLUE<<doctor<<" :" << "2. Do you have difficulty moving or using certain joints, such as your knees, hands, or hips?\n" << RESET;
    cout << CYAN<<patientName << " : "; cout << RESET;
    getline(cin, response); cin.ignore();

    cout << "\n" << BLUE<<doctor<<" :" << "3. Have you noticed any redness or warmth around your joints, or increased pain after physical activity?\n" << RESET;
    cout << CYAN<<patientName << " : "; cout << RESET;
    getline(cin, response); cin.ignore();

    cout << "\n" << BLUE << doctor << ": For your Arthritis, here are your prescribed medications with their timings:\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));

    cout << GREEN << "1. Methotrexate (Disease-modifying antirheumatic drug)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << doctor << ": Take Methotrexate once a week on Monday at 8:00 PM.\n";

    cout << "\n" << GREEN << "2. Prednisone (Corticosteroid)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << doctor << ": Take Prednisone once daily at 9:00 AM.\n";

    cout << "\n" << GREEN << "3. Hydroxychloroquine (Antimalarial, immunosuppressant)\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
    cout << doctor << ": Take Hydroxychloroquine twice daily at 8:00 AM and 8:00 PM.\n";

    cout << "\n" << doctor << ": Please adhere to these timings to reduce inflammation and manage pain effectively.\n";
    this_thread::sleep_for(chrono::seconds(2));

    cout << "\n" << GREEN << "Consultation completed. We wish you a speedy recovery!\n" << RESET;
    this_thread::sleep_for(chrono::seconds(2));
	}
}else {
            // If the disease is unrecognized, prompt for re-entry or exit
            cout << RED << "Sorry, we currently don't have consultation options for '" << disease << "'.\n" << RESET;
            cout << YELLOW << "Would you like to re-enter the disease or exit? (re-enter/exit): " << RESET;
            string response;
            getline(cin, response);
            transform(response.begin(), response.end(), response.begin(), ::tolower);

            if (response == "exit") {
                exit = true; // Exit the loop
            } else {
                cout << "Please enter the disease for consultation: ";
                getline(cin, disease);
                continue;
            }
        }

        cout << "\n" << BLUE << "Do you want to consult for another disease? (yes/no): " << RESET;
        string response;
        getline(cin, response);
        transform(response.begin(), response.end(), response.begin(), ::tolower);
        if (response == "no") {
            exit = true;
        } else {
            cout << "Enter the disease for the next consultation: ";
            getline(cin, disease);
        }
    }

    cout << "Thank you for using the consultation system. Stay healthy!\n";
}


// Appointment System
void bookAppointment(const string& doctorName, const string& patientName) {
    int timeSlot;
    bool validSlot = false;

    while (!validSlot) {
        cout << "\nAvailable time slots for " << doctorName << ":\n";
        
        string green = "\033[1;32m"; 
        string red = "\033[1;31m";
        string reset = "\033[0m";     

        cout << GREEN << "1.  9:00 AM - 10:00 AM - AVAILABLE" << RESET << endl;
        cout << RED  << "2. 10:00 AM - 11:00 AM - BOOKED" << RESET << endl;
        cout << GREEN << "3. 11:00 AM - 12:00 PM - AVAILABLE" << RESET << endl;
        cout << GREEN << "4.  2:00 PM - 3:00 PM - AVAILABLE" << RESET << endl;
        cout << RED   << "5.  3:00 PM - 4:00 PM - BOOKED" << RESET << endl;

        cout << "\nEnter your preferred time slot: ";
        cin >> timeSlot;
        cin.ignore();

        switch (timeSlot) {
            case 1:
                cout << green << "Appointment confirmed for " << patientName << " with " << doctorName << " at 9:00 AM - 10:00 AM." << reset << endl;
                validSlot = true;
                break;
            case 3:
                cout << green << "Appointment confirmed for " << patientName << " with " << doctorName << " at 11:00 AM - 12:00 PM." << reset << endl;
                validSlot = true;
                break;
            case 4:
                cout << green << "Appointment confirmed for " << patientName << " with " << doctorName << " at 2:00 PM - 3:00 PM." << reset << endl;
                validSlot = true;
                break;
            case 2:
            case 5:
                cout << red << "The selected time slot is BOOKED. Please choose an available time slot." << reset << endl;
                break;
            default:
                cout << red << "Invalid time slot. Please choose a valid time slot." << reset << endl;
        }

        if (!validSlot) {
            this_thread::sleep_for(chrono::seconds(2));
        }
    }
}

void doctorConsultation(const string& doctorName, const string& patientName, const string& disease, double consultationFee) {
	handlePayment(consultationFee);
    cout<<YELLOW << "\n--- Consultation Session ---\n"<<RESET;
    cout<<GREEN << "\nPlease Wait...\n"<<RESET;
    this_thread::sleep_for(chrono::seconds(15));

    cout << doctorName << " is now consulting with " << patientName << endl;

    consultWithDiseases(disease, doctorName, patientName);  // Continue consultation
}
void viewPatientDetails(const map<string, Patient>& patientDatabase) {
    string patientName;
    
    // Clear the input buffer and then capture the full patient name
    cout << "Enter the patient's name to view details: ";
    getline(cin, patientName); cin.ignore();

    // Check if the patient exists in the database
    auto it = patientDatabase.find(patientName);
    if (it != patientDatabase.end()) {
        const Patient& patient = it->second;
    cout << CYAN << "\n--- Patient Details ---" << RESET << endl;
    cout << BLUE << "Patient Name: " << RESET << GREEN << patient.name << RESET << endl;
    cout << BLUE << "Gender: " << RESET << GREEN << patient.gender << RESET << endl;
    cout << BLUE << "Age: " << RESET << YELLOW << patient.age << " years" << RESET << endl;
    cout << BLUE << "Disease: " << RESET << GREEN << patient.disease << RESET << endl;
    cout << BLUE << "Visited Hospital: " << RESET << YELLOW << patient.visitCount << " times" << RESET << endl;
        
        // Display the consulted doctors
        if (!patient.consultedDoctors.empty()) {
            cout << "\nDoctors Consulted:\n";
            for (const string& doctor : patient.consultedDoctors) {
                cout << doctor << endl;
            }
        } else {
            cout << "No doctors consulted yet.\n";
        }
    } else {
        cout << "\nPatient not found!\n";
    }
}
void loadPatientDatabase(map<string, Patient>& patientDatabase) {
    ifstream inFile("patientDatabase.txt");
    if (!inFile.is_open()) {
        cout << "Patient database file not found or could not be opened.\n";
        return;
    }

    string line;
    Patient tempPatient;
    while (getline(inFile, line)) {
        if (line.find("Patient Name: ") == 0) {
            tempPatient.name = line.substr(14);
        } else if (line.find("Gender: ") == 0) {
            tempPatient.gender = line.substr(8);
        } else if (line.find("Age: ") == 0) {
            tempPatient.age = stoi(line.substr(5));
        } else if (line.find("Disease: ") == 0) {
            tempPatient.disease = line.substr(9);
        } else if (line.find("Visit Count: ") == 0) {
            tempPatient.visitCount = stoi(line.substr(13));
        } else if (line.find("Consulted Doctors: ") == 0) {
            string doctors = line.substr(19);
            tempPatient.consultedDoctors.clear();
            size_t pos = 0;
            while ((pos = doctors.find(", ")) != string::npos) {
                tempPatient.consultedDoctors.push_back(doctors.substr(0, pos));
                doctors.erase(0, pos + 2);
            }
            if (!doctors.empty()) {
                tempPatient.consultedDoctors.push_back(doctors);
            }
        } else if (line.find("------------------------") == 0) {
            patientDatabase[tempPatient.name] = tempPatient;
            tempPatient = {};  // Reset temporary patient
        }
    }
    inFile.close();
    cout << "Patient database loaded successfully.\n";
}

// Function to update the patient database file
void updatePatientDatabase(const map<string, Patient>& patientDatabase) {
    ofstream outFile("patientDatabase.txt");
    if (outFile.is_open()) {
        for (const auto& patientEntry : patientDatabase) {
            const Patient& patient = patientEntry.second;
            outFile << "Patient Name: " << patient.name << endl;
            outFile << "Gender: " << patient.gender << endl;
            outFile << "Age: " << patient.age << endl;
            outFile << "Disease: " << patient.disease << endl;
            outFile << "Visit Hospital: " << patient.visitCount << endl;

            // Save Consulted Doctors
            outFile << "Consulted Doctors: ";
            for (size_t i = 0; i < patient.consultedDoctors.size(); ++i) {
                outFile << patient.consultedDoctors[i];
                if (i < patient.consultedDoctors.size() - 1) outFile << ", ";
            }
            outFile << endl;

            outFile << "------------------------" << endl;
        }
        outFile.close();
        cout << "Patient data has been updated successfully in the database file.\n";
    } else {
        cout << "Error opening the file to update patient data.\n";
    }
}
void handlePatientVisit(map<string, Patient>& patientDatabase) {
    string patientName, disease,gender;
    cout << GREEN << "Enter your name(Patient): " << RESET;
    getline(cin, patientName);

    if (patientDatabase.find(patientName) == patientDatabase.end()) {
        // New patient, collect details
        Patient newPatient;
        cout << GREEN << "Enter age: " << RESET;
        cin >> newPatient.age;
        cin.ignore();
        cout<<GREEN <<"Enter your Gender: ";
        cin>>gender;
        cin.ignore();  // Clear the newline
        newPatient.gender=gender;
        newPatient.name = patientName;  // Ensure name is recorded
        newPatient.visitCount = 1;      // First visit
        patientDatabase[patientName] = newPatient;
		patientDatabase[gender] = newPatient;
        cout << GREEN << "Welcome, " << patientName << ". This is your 1st visit to the hospital." << RESET << endl;
    } else {
        // Existing patient
        Patient& existingPatient = patientDatabase[patientName];

        // Display patient details
        cout << GREEN << "Welcome back, " << patientName << "!" << RESET << endl;
        cout << YELLOW << "Age: " << existingPatient.age << " years" << RESET << endl;
        cout << YELLOW << "Previous Disease: " << existingPatient.disease << RESET << endl;
        cout << YELLOW << "Gender: " << existingPatient.gender << RESET << endl;

        // Increment visit count
        existingPatient.visitCount++;  // Increment visit count

        // Display the nth visit message
        string visitMessage;
        if (existingPatient.visitCount == 1) {
            visitMessage = "This is your 1st visit.";
        } else if (existingPatient.visitCount == 2) {
            visitMessage = "This is your 2nd visit.";
        } else if (existingPatient.visitCount == 3) {
            visitMessage = "This is your 3rd visit.";
        } else {
            visitMessage = "This is your " + to_string(existingPatient.visitCount) + "th visit.";
        }

        cout << BLUE << visitMessage << RESET << endl;
    }

    // Ask the patient for the disease
    cout << GREEN << "Please enter the disease for consultation: " << RESET;
    getline(cin, disease);

    // Update the patient's disease record
    patientDatabase[patientName].disease = disease;


    // Check if disease exists in the map of doctors
    if (diseaseDoctorMap.find(disease) != diseaseDoctorMap.end()) {
        cout << BLUE << "Available doctors for " << disease << " consultation:\n" << RESET;
        const auto& doctors = diseaseDoctorMap[disease];
        for (size_t i = 0; i < doctors.size(); ++i) {
            cout << (i + 1) << ". " << doctors[i].name 
                 << "\n  Specialty: " << doctors[i].specialty
                 << "\n  Fee: " << doctors[i].fee
                 << "\n  Experience: " << doctors[i].experience << " years" << endl;
        }

        cout << GREEN << "Which doctor would you like to consult? (Enter doctor number): " << RESET;
        int doctor_choice;
        cin >> doctor_choice;
        cin.ignore();  // Clear the newline

        if (doctor_choice >= 1 && doctor_choice <= doctors.size()) {
            const auto& selectedDoctor = doctors[doctor_choice - 1];
            cout << CYAN << "Doctor: " << selectedDoctor.name << endl;
            cout << "Specialty: " << selectedDoctor.specialty << endl;
            cout << "Fee: " << selectedDoctor.fee << endl;
            cout << "Experience: " << selectedDoctor.experience << " years" << endl;

            // Add doctor to the patient's consultation history
            patientDatabase[patientName].consultedDoctors.push_back(selectedDoctor.name);

            double consultationFee = selectedDoctor.fee;
            // Book the appointment and start consultation
            bookAppointment(selectedDoctor.name, patientName);
            doctorConsultation(selectedDoctor.name, patientName, disease, consultationFee);
        } else {
            cout << RED << "Invalid doctor choice.\n" << RESET;
        }
    } else {
        cout << RED << "We don't offer consultations for this disease yet.\n" << RESET;
    }

    // Update the patient database after the visit
    updatePatientDatabase(patientDatabase);
}
int main() {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
	
    map<string, Patient> patientDatabase;
    loadPatientDatabase(patientDatabase);        
	int width=90;
	int width1=80;
	int width2=60;
	cout<<RED;
    cout<<setw(width) << "====================================================================\n";
    cout<<setw(width1) << "     Welcome to the Agha Khan University Hospital\n";
    cout<<setw(width) << "====================================================================\n"<<RESET;
    cout<<GREEN;
    cout<<"\n\t\t\t\t We Have Consultation and Medication Of these Diseses: "<<RESET<<endl;
    cout<<RED<<"\n Blood Pressure, Typhoid, Diabetes, Influenza, Dementia, Diarrhea,\n Alzhiemer, Cholera, Asthma, Pneumonia, Anemia, Tonsillitis,\n Food Poinsoning, High Cholestrol, HypoCalcemia, Arthritis, Hepatitis A, Hepatitis B,\n Cavity, Tooth Decay, Pimples, Heat Stroke, Acne"<<endl;
	cout<<RESET;
    while (true) {
        int doctor_choice;
        
        cout<<endl;
        const string RED = "\033[1;31m";    
const string GREEN = "\033[1;32m";  
const string BLUE = "\033[1;34m";   
const string YELLOW = "\033[1;33m"; 
const string RESET = "\033[0m"; 
const string BLACK= "\033[0;30m";
const string MAGNETA= "\033[0;35m";
const string CYAN= "\033[0;36m";
const string WHITE= "\033[0;37m";
 cout << CYAN << "\n1. View Details of Patient" << RESET << endl;
    cout << GREEN << "2. Appointment System" << RESET << endl;
    cout << YELLOW << "3. Exit" << RESET << endl;
    cout << "Please select an option: ";        while (!(cin >> doctor_choice) || doctor_choice < 1 || doctor_choice > 3) {
            cout<<RED << "Invalid input. Please enter a number between 1 and 3: "<<RESET;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Clear the input buffer
        }
        cin.ignore();
        if (doctor_choice == 1) {
            viewPatientDetails(patientDatabase); 
        } else if (doctor_choice == 2) {
            handlePatientVisit(patientDatabase);  
        } else if (doctor_choice == 3) {
            cout<<BLUE << "\n\n\n\n			Thank you for visiting The Agha Khan Hospital!\n"<<RESET;
            updatePatientDatabase(patientDatabase);
            break;
        } else {
            cout<<RED << "\nInvalid choice. Please try again.\n"<<RESET;
        }
    }

    return 0;
}
