#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <ctime>

bool isSecure(const std::vector<char>& password) {
    if (password.size() < 6) return false;

    bool all_same = true;
    bool has_lower = false;
    bool has_upper = false;
    bool has_digit = false;
    bool has_special = false;

    for (size_t i = 0; i < password.size(); ++i) {
        char ch = password[i];
        if (i > 0 && ch != password[0]) {
            all_same = false;
        }

        if (std::islower(ch)) has_lower = true;
        else if (std::isupper(ch)) has_upper = true;
        else if (std::isdigit(ch)) has_digit = true;
        else has_special = true;
    }

    if (all_same) return false;

    int types_count = (has_lower ? 1 : 0) + (has_upper ? 1 : 0) + (has_digit ? 1 : 0) + (has_special ? 1 : 0);
    if (types_count <= 1) return false;

    if (password.size() > 6 && has_lower && has_upper && has_digit && has_special) {
        return true;
    }

    return false;
}

std::vector<char> generatePassword() {
    const std::string lower = "abcdefghijklmnopqrstuvwxyz";
    const std::string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string digits = "0123456789";
    const std::string special = "!@#$%^&*()-_=+[]{}|;:',.<>?";
    const std::string all = lower + upper + digits + special;

    std::vector<char> password;
    password.push_back(lower[std::rand() % lower.length()]);
    password.push_back(upper[std::rand() % upper.length()]);
    password.push_back(digits[std::rand() % digits.length()]);
    password.push_back(special[std::rand() % special.length()]);

    int length = 8 + std::rand() % 5;
    while (password.size() < static_cast<size_t>(length)) {
        password.push_back(all[std::rand() % all.length()]);
    }

    for (size_t i = password.size() - 1; i > 0; --i) {
        size_t j = std::rand() % (i + 1);
        std::swap(password[i], password[j]);
    }

    return password;
}

int main() {
    system("chcp 1251>null");

    std::srand(std::time(nullptr));

    std::string input;
    std::cout << "Enter password: ";
    std::cin >> input;

    std::vector<char> password(input.begin(), input.end());

    if (isSecure(password)) {
        std::cout << "Password is secure." << std::endl;
    }
    else {
        std::cout << "Password is insecure." << std::endl;
        std::vector<char> generated = generatePassword();
        std::cout << "Generated secure password: ";
        for (char ch : generated) {
            std::cout << ch;
        }
        std::cout << std::endl;
    }

    return 0;
}
