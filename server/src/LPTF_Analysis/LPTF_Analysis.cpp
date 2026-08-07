#include "LPTF_Analysis.hpp"
#include <algorithm>
#include <cctype>

// ── Constructeur ─────────────────────────────────────────────────────────────
LPTF_Analysis::LPTF_Analysis()

    : _phone_regex(R"(\+?[\d][\d\s\-\.\(\)]{8,14}[\d])")

    // Email: user@domain.com
    , _email_regex(R"([a-zA-Z0-9._%+\-]+@[a-zA-Z0-9.\-]+\.[a-zA-Z]{2,})")

    // Passwords: password: xxx, pwd=xxx, mot de passe: xxx
    , _password_regex(
        R"((?:password|passwd|pwd|pass|mot\s+de\s+passe)\s*[:=]\s*(\S+))",
        std::regex::icase
    )

    // Credit Cards: 16 digits with optional spaces or dashes
    , _card_regex(R"(\b(?:\d{4}[\s\-]?){3}\d{4}\b)")
{}

// ── Constructeur par copie ───────────────────────────────────────────────────
LPTF_Analysis::LPTF_Analysis(const LPTF_Analysis& other)
    : _phone_regex(other._phone_regex)
    , _email_regex(other._email_regex)
    , _password_regex(other._password_regex)
    , _card_regex(other._card_regex)
{}

// ── Opérateur d'affectation ──────────────────────────────────────────────────
LPTF_Analysis& LPTF_Analysis::operator=(const LPTF_Analysis& other)
{
    if (this != &other) {
        _phone_regex    = other._phone_regex;
        _email_regex    = other._email_regex;
        _password_regex = other._password_regex;
        _card_regex     = other._card_regex;
    }
    return *this;
}

// ── Destructeur ──────────────────────────────────────────────────────────────
LPTF_Analysis::~LPTF_Analysis() {}

// ── luhn_check() ─────────────────────────────────────────────────────────────

bool LPTF_Analysis::luhn_check(const std::string& number) const
{

    std::string digits;
    for (char c : number) {
        if (std::isdigit(c))
            digits += c;
    }

    if (digits.size() < 13 || digits.size() > 19)
        return false;

    int sum = 0;
    bool alternate = false;

    //From right to left, double every second digit and subtract 9 if the result is greater than 9
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--) {
        int n = digits[i] - '0';

        if (alternate) {
            n *= 2;
            if (n > 9)
                n -= 9;
        }

        sum += n;
        alternate = !alternate;
    }


    return (sum % 10 == 0);
}

// ── find_phones() ────────────────────────────────────────────────────────────
std::vector<std::string> LPTF_Analysis::find_phones(
    const std::string& text) const
{
    std::vector<std::string> results;
    auto begin = std::sregex_iterator(text.begin(), text.end(), _phone_regex);
    auto end   = std::sregex_iterator();

    for (auto it = begin; it != end; ++it) {
        std::string match = it->str();


        int dot_count = std::count(match.begin(), match.end(), '.');
        if (dot_count >= 3)
            continue;

        results.push_back(match);
    }

    return results;
}

// ── find_emails() ────────────────────────────────────────────────────────────
std::vector<std::string> LPTF_Analysis::find_emails(
    const std::string& text) const
{
    std::vector<std::string> results;
    auto begin = std::sregex_iterator(text.begin(), text.end(), _email_regex);
    auto end   = std::sregex_iterator();

    for (auto it = begin; it != end; ++it)
        results.push_back(it->str());

    return results;
}

// ── find_passwords() ─────────────────────────────────────────────────────────
std::vector<std::string> LPTF_Analysis::find_passwords(
    const std::string& text) const
{
    std::vector<std::string> results;
    auto begin = std::sregex_iterator(text.begin(), text.end(),
                                       _password_regex);
    auto end   = std::sregex_iterator();

    for (auto it = begin; it != end; ++it) {
        // Група 1 містить саме значення пароля (після = або :)
        if ((*it).size() > 1)
            results.push_back((*it)[1].str());
        else
            results.push_back(it->str());
    }

    return results;
}

// ── find_cards() ─────────────────────────────────────────────────────────────
std::vector<std::string> LPTF_Analysis::find_cards(
    const std::string& text) const
{
    std::vector<std::string> results;
    auto begin = std::sregex_iterator(text.begin(), text.end(), _card_regex);
    auto end   = std::sregex_iterator();

    for (auto it = begin; it != end; ++it) {
        std::string match = it->str();
        // Додатково перевіряємо через алгоритм Луна
        if (luhn_check(match))
            results.push_back(match);
    }

    return results;
}

// ── analyze() ────────────────────────────────────────────────────────────────
AnalysisResult LPTF_Analysis::analyze(const std::string& text) const
{
    AnalysisResult result;
    result.phone_numbers      = find_phones(text);
    result.email_addresses    = find_emails(text);
    result.potential_passwords = find_passwords(text);
    result.credit_card_numbers = find_cards(text);
    return result;
}