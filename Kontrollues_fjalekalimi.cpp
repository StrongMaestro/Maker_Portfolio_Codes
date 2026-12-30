#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

std::vector<string> commonPasswords = {
    "password", "123456", "qwerty", "abc123", "123456789", "12345678", "qwertyuiop"
};

void lowercaser(string& s){
    for(int i = 0; i < s.size(); i++){
        s[i] = std::tolower(s[i]);
    }
}

bool isCommonPassword(const string& input) {
    string lower = input;
    lowercaser(lower);
    for (const string& word : commonPasswords) {
        if (word == lower) {
            return true;
        }
    }
    return false;
}

bool hasLower(const string& s) {
    for (char c : s) if (islower(c)) return true;
    return false;
}

bool hasUpper(const string& s) {
    for (char c : s) if (isupper(c)) return true;
    return false;
}

bool hasDigit(const string& s) {
    for (char c : s) if (isdigit(c)) return true;
    return false;
}

bool hasSymbol(const string& s) {
    for (char c : s) if (!isalnum(c)) return true;
    return false;
}

bool hasRepeats(const string& s) {
    for (int i = 1; i < s.size(); i++) {
        if (s[i] == s[i - 1]) return true;
    }
    return false;
}

// kontrollojme karaktere te njepasnjeshem (123, abc)
bool hasSequence(const string& s) {
    for (int i = 2; i < s.size(); i++) {
        if (s[i] == s[i - 1] + 1 && s[i - 1] == s[i - 2] + 1)
            return true;
        if (s[i] == s[i - 1] - 1 && s[i - 1] == s[i - 2] - 1)
            return true;
    }
    return false;
}

// perllogarisim numrin total te karaktereve te mundshme
int getCharsetSize(const string& s) {
    int size = 0;
    if (hasLower(s)) size += 26;
    if (hasUpper(s)) size += 26;
    if (hasDigit(s)) size += 10;
    if (hasSymbol(s)) size += 32;
    return size;
}

// perllogarisim entropine
double calculateEntropy(const string& s) {
    int charset = getCharsetSize(s);
    if (charset == 0) return 0;
    return s.size() * log2(charset);
}

// llogaritja e vleresimit te fjalekalimit
int scorePassword(const string& s) {
    int score = 0;

    if (s.size() >= 12) score += 30;
    else if (s.size() >= 8) score += 20;
    else score += 10;

    if (hasLower(s)) score += 10;
    if (hasUpper(s)) score += 10;
    if (hasDigit(s)) score += 15;
    if (hasSymbol(s)) score += 15;

    if (hasRepeats(s)) score -= 10;
    if (hasSequence(s)) score -= 15;
    if (isCommonPassword(s)) score -= 30;

    double entropy = calculateEntropy(s);
    if (entropy > 80) score += 20;
    else if (entropy > 60) score += 15;
    else if (entropy > 40) score += 10;

    // ne rast errori
    if (score < 0) score = 0;
    if (score > 100) score = 100;

    return score;
}

string getStrengthLabel(int score) {
    if (score < 30) return "I DOBET";
    if (score < 60) return "MESATAR";
    if (score < 80) return "I FORTE";
    return "SHUME I FORTE";
}

    // afishojme dobesite
vector<string> findWeakness(const string& password) {
    vector<string> weakness;

    if (password.size() < 8)
        weakness.push_back("Fjalekalimi eshte shume i shkurter.");

    if (hasRepeats(password))
        weakness.push_back("Ka karaktere te perseritura.");

    if (hasSequence(password))
        weakness.push_back("Ka sekuenca te parashikueshme (123, abc...).");

    if (isCommonPassword(password))
        weakness.push_back("Eshte fjalekalim shume i zakonshem.");

    return weakness;
}


int main() {
    string password;

    cout << "Vendosni fjalekalimin: ";
    cin >> password;

    int score = scorePassword(password);
    double entropy = calculateEntropy(password);

    vector<string> weakness = findWeakness(password);

    cout << "\n--- Analiza e Fjalekalimit ---\n";
    cout << "Rezultati: " << score << "/100\n";
    cout << "Fortesia: " << getStrengthLabel(score) << "\n";
    cout << "Entropia: " << entropy << " bits\n";

    cout << "\nA permban:\n";
    cout << "- Germa te vogla: " << (hasLower(password) ? "PO" : "JO") << "\n";
    cout << "- Germa te medha: " << (hasUpper(password) ? "PO" : "JO") << "\n";
    cout << "- Numra: " << (hasDigit(password) ? "PO" : "JO") << "\n";
    cout << "- Simbole: " << (hasSymbol(password) ? "PO" : "JO") << "\n";
    for(string w : weakness){
        cout << w << "\n";
    }

    return 0;
}