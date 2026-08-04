#pragma once

#include <string>
#include <vector>
#include <regex>

// ── Analysis Result ───────────────────────────────────────────────────────
struct AnalysisResult {
    std::vector<std::string> phone_numbers;
    std::vector<std::string> email_addresses;
    std::vector<std::string> potential_passwords;
    std::vector<std::string> credit_card_numbers;
};

class LPTF_Analysis {
private:
    // Regular expressions are compiled once in the constructor
    std::regex _phone_regex;
    std::regex _email_regex;
    std::regex _password_regex;
    std::regex _card_regex;

    
    // Filters out random numbers that are not real credit cards
    bool luhn_check(const std::string& number) const;

    // Internal search methods
    std::vector<std::string> find_phones(const std::string& text) const;
    std::vector<std::string> find_emails(const std::string& text) const;
    std::vector<std::string> find_passwords(const std::string& text) const;
    std::vector<std::string> find_cards(const std::string& text) const;

public:
    // ── Forme canonique de Coplien ──────────────────────────────────────────
    LPTF_Analysis();
    LPTF_Analysis(const LPTF_Analysis& other);
    LPTF_Analysis& operator=(const LPTF_Analysis& other);
    ~LPTF_Analysis();

    // Main analysis function that returns all found sensitive information
    AnalysisResult analyze(const std::string& text) const;
};