#include <iostream>
using namespace std;
// Include the string library
#include <string>
#include <vector>

bool isPalindrom (string str) {
    int str_len = str.length();
    if (str_len <= 1) {
        return true;
    } 
    int j = str_len -1; 
    str_len /= 2;
        for (int i = 0; i < str_len; i++) {
            if (str[i] != str[j]){
                return false;
                break;
            }
            j--;
        }
    //cout << endl;
    return true;
}

/*
    Erzeuge alle Teilstrings
*/

string longestPalindromSubstring(string str) {
    int str_len = str.length();
    string pal_str = "";
    for (int i = 0; i < str_len; i++) {
        for (int j = str_len; j > i; j--) {
            string sub_str = str.substr(i, (j-i));
            if (isPalindrom(sub_str)) {
                if (pal_str.length() < sub_str.length()) {
                    pal_str = sub_str;
                }
            }
        }
    }
    return pal_str;

}

int main() {
    system("chcp 65001 > nul");

    
    struct TestCase_simple {
        string input;
        bool expected;
    };

    vector<TestCase_simple> testCases_simple = {
        {"abba", true},
        {"racecar", true},
        {"a", true},
        {"121", true},
        {"1221", true},
        {"madam", true},
        {"noon", true},
        {"", true},
        {"abc", false},
        {"hello", false},
        {"abcda", false},
        {"palindrome", false},
        {"ab", false},
        {"abcdcaa", false}
    };

    int passed = 0;
    for (size_t i = 0; i < testCases_simple.size(); ++i) {
        const auto& test = testCases_simple[i];
        bool result = isPalindrom(test.input);
        if (result == test.expected) {
            cout << "[✓] Test " << i + 1 << " passed: \"" << test.input << "\"" << endl;
            passed++;
        } else {
            cout << "[✗] Test " << i + 1 << " failed: \"" << test.input << "\" → got " 
                 << result << ", expected " << test.expected << endl;
        }
    }

    cout << "\nErfolgreich bestanden: " << passed << " / " << testCases_simple.size() << endl;

    // Teststruktur
    struct TestCase_LPS {
        string input;
        vector<string> expected_outputs;  // manche Palindrome sind doppelt gültig
    };

    
    vector<TestCase_LPS> testCases_LPS = {
        {"babad", {"bab", "aba"}},
        {"cbbd", {"bb"}},
        {"a", {"a"}},
        {"ac", {"a", "c"}},
        {"forgeeksskeegfor", {"geeksskeeg"}},
        {"abacdfgdcaba", {"aba"}},
        {"abcdcba", {"abcdcba"}},
        {"banana", {"anana"}},
        {"abc", {"a", "b", "c"}},
        {"", {""}},
        {"abcddcbae", {"abcddcba"}},
        {"aaabaaaa", {"aaabaaa"}}
    };

    int passed_LPS = 0;

    for (size_t i = 0; i < testCases_LPS.size(); ++i) {
        const auto& test = testCases_LPS[i];
        string result = longestPalindromSubstring(test.input);

        bool match = false;
        for (const string& expected : test.expected_outputs) {
            if (result == expected) {
                match = true;
                break;
            }
        }

        if (match) {
            cout << "[✓] Test " << i + 1 << " passed: \"" << test.input << "\" → \"" << result << "\"" << endl;
            passed_LPS++;
        } else {
            cout << "[✗] Test " << i + 1 << " failed: \"" << test.input << "\" → \"" 
                 << result << "\", expected one of: ";
            for (const string& expected : test.expected_outputs)
                cout << "\"" << expected << "\" ";
            cout << endl;
        }
    }

    cout << "\nErfolgreich bestanden: " << passed_LPS << " / " << testCases_LPS.size() << endl;

    return 0;
}