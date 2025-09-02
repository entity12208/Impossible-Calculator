#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

// Function to compare two large numbers represented as strings
bool is_greater_or_equal(const std::string& a, const std::string& b) {
    if (a.length() > b.length()) {
        return true;
    }
    if (a.length() < b.length()) {
        return false;
    }
    return a >= b;
}

// Function to subtract two large numbers represented as strings
std::string subtract(std::string a, std::string b) {
    std::string result = "";
    int n1 = a.length(), n2 = b.length();
    std::reverse(a.begin(), a.end());
    std::reverse(b.begin(), b.end());

    int carry = 0;
    for (int i = 0; i < n2; ++i) {
        int sub = ((a[i] - '0') - (b[i] - '0') - carry);
        if (sub < 0) {
            sub = sub + 10;
            carry = 1;
        } else {
            carry = 0;
        }
        result.push_back(sub + '0');
    }

    for (int i = n2; i < n1; ++i) {
        int sub = ((a[i] - '0') - carry);
        if (sub < 0) {
            sub = sub + 10;
            carry = 1;
        } else {
            carry = 0;
        }
        result.push_back(sub + '0');
    }

    std::reverse(result.begin(), result.end());

    // Remove leading zeros
    size_t first_digit = result.find_first_not_of('0');
    if (std::string::npos == first_digit) {
        return "0";
    }
    return result.substr(first_digit);
}

// Function to multiply a large number string by a single digit
std::string multiply_by_digit(const std::string& num, int digit) {
    if (digit == 0) return "0";
    if (digit == 1) return num;

    std::string result = "";
    int carry = 0;
    std::string temp_num = num;
    std::reverse(temp_num.begin(), temp_num.end());

    for (char c : temp_num) {
        int product = (c - '0') * digit + carry;
        result.push_back((product % 10) + '0');
        carry = product / 10;
    }

    while (carry > 0) {
        result.push_back((carry % 10) + '0');
        carry /= 10;
    }

    std::reverse(result.begin(), result.end());
    return result;
}

// Function to add two large numbers represented as strings
std::string add(std::string a, std::string b) {
    std::string result = "";
    std::reverse(a.begin(), a.end());
    std::reverse(b.begin(), b.end());

    int carry = 0;
    for (size_t i = 0; i < a.length() || i < b.length() || carry; ++i) {
        int sum = carry;
        if (i < a.length()) sum += a[i] - '0';
        if (i < b.length()) sum += b[i] - '0';
        result.push_back((sum % 10) + '0');
        carry = sum / 10;
    }

    std::reverse(result.begin(), result.end());
    return result;
}

// Function to multiply two large numbers represented as strings
std::string multiply_strings(std::string num1, std::string num2) {
    if (num1 == "0" || num2 == "0") return "0";
    
    // Remove decimal points for multiplication
    size_t dot_pos1 = num1.find('.');
    size_t dot_pos2 = num2.find('.');
    int decimal_places = 0;
    if (dot_pos1 != std::string::npos) {
        decimal_places += num1.length() - dot_pos1 - 1;
        num1.erase(dot_pos1, 1);
    }
    if (dot_pos2 != std::string::npos) {
        decimal_places += num2.length() - dot_pos2 - 1;
        num2.erase(dot_pos2, 1);
    }

    std::reverse(num1.begin(), num1.end());
    std::reverse(num2.begin(), num2.end());
    
    std::vector<int> temp_result(num1.length() + num2.length(), 0);

    for (size_t i = 0; i < num1.length(); ++i) {
        for (size_t j = 0; j < num2.length(); ++j) {
            temp_result[i + j] += (num1[i] - '0') * (num2[j] - '0');
        }
    }

    std::string result_str = "";
    int carry = 0;
    for (size_t i = 0; i < temp_result.size(); ++i) {
        int sum = temp_result[i] + carry;
        result_str.push_back((sum % 10) + '0');
        carry = sum / 10;
    }

    std::reverse(result_str.begin(), result_str.end());
    
    // Remove leading zeros
    size_t first_digit = result_str.find_first_not_of('0');
    if (std::string::npos == first_digit) {
        return "0";
    }
    result_str = result_str.substr(first_digit);

    // Insert decimal point
    if (decimal_places > 0) {
        if (decimal_places >= result_str.length()) {
            result_str.insert(0, decimal_places - result_str.length() + 1, '0');
            result_str.insert(1, ".");
        } else {
            result_str.insert(result_str.length() - decimal_places, ".");
        }
    }

    return result_str;
}

// Main function to calculate sqrt(2)
std::string calculate_sqrt2(int precision) {
    if (precision <= 0) {
        return "1";
    }

    std::string result = "1";
    std::string dividend = "2";
    for (int i = 0; i < precision; ++i) {
        dividend += "00";
        std::string test_divisor = "2" + result;
        int digit = 0;
        
        for (int d = 9; d >= 0; --d) {
            std::string temp_test_divisor = test_divisor;
            temp_test_divisor += std::string(1, d + '0');
            std::string temp_product = multiply_by_digit(temp_test_divisor, d);
            
            if (is_greater_or_equal(dividend, temp_product)) {
                digit = d;
                dividend = subtract(dividend, temp_product);
                result += std::string(1, digit + '0');
                break;
            }
        }
    }
    result.insert(1, ".");
    return result;
}

int main() {
    int precision;
    std::cout << "Enter the number of decimal digits to calculate for sqrt(2): ";
    std::cin >> precision;

    std::cout << "Calculating the square root of 2 to " << precision << " digits..." << std::endl;
    std::string sqrt_2_val = calculate_sqrt2(precision);

    std::cout << "\nThe square root of 2 is approximately:\n" << sqrt_2_val << std::endl;

    std::cout << "\nTo verify the calculation, we will square the result." << std::endl;
    std::string squared_result = multiply_strings(sqrt_2_val, sqrt_2_val);
    std::cout << "The square of the calculated value is approximately:\n" << squared_result << std::endl;

    return 0;
}
