#include <bits/stdc++.h>
using namespace std;
class MPIN
{
private:
    unordered_set<string> common = {"1111", "2222", "3333", "4444", "5555", "6666", "7777", "8888", "9999", "1234", "5678", "7890", "0000", "2580", "111111", "222222", "333333", "444444", "555555", "666666", "777777", "888888", "999999", "000000", "123456", "123123", "654321", "567890"};

public:
    bool isCommon(const string &pin)
    {
        return common.find(pin) != common.end();
    }
    bool isValidPIN(const string &pin)
    {
        if (pin.length() != 4)
            return false;
        for (char ch : pin)
            if (ch < '0' || ch > '9')
            {
                return false;
            }
        return true;
    }
    bool isValidNewPin(const string &newpin)
    {
        if (newpin.length() != 6)
        {
            return false;
        }
        for (char ch : newpin)
        {
            if (ch < '0' || ch > '9')
            {
                return false;
            }
        }
        return true;
    }
};
bool calendar(string &DOB)
{
    // Split into parts based on '/' so that one valid digit can also be insert
    vector<string> parts;
    stringstream ss(DOB);
    string temp;

    while (getline(ss, temp, '/'))
        parts.push_back(temp);

    if (parts.size() != 3)
    {
        // cout << "Invalid. Please use format DD/MM/YYYY\n";
        return false;
    }

    string oneD = parts[0];
    string oneM = parts[1];
    string yyyy = parts[2];

    if (oneD.length() == 1)
        oneD = "0" + oneD;
    if (oneM.length() == 1)
        oneM = "0" + oneM;

    // Reconstruct DOB in standard format
    DOB = oneD + "/" + oneM + "/" + yyyy;

    if (DOB.length() != 10 || DOB[2] != '/' || DOB[5] != '/')
    {
        // cout << "Invalid.Please print in this format DD/MM/YYYY";
        return false;
    }
    for (int i = 0; i < DOB.size(); ++i)
    {
        if (i == 2 || i == 5)
            continue;
        if (DOB[i] < '0' || DOB[i] > '9')
            return false;
    }

    string dd = DOB.substr(0, 2);

    string mm = DOB.substr(3, 2);

    yyyy = DOB.substr(6, 4);
    int day = stoi(dd);
    int month = stoi(mm);
    int year = stoi(yyyy);

    if (day > 31 || day <= 0)
    {
        // cout << "Invalid Date:" << endl;
        return false;
    }
    if (month > 12 || month <= 0)
    {
        // cout << "Invalid Month:" << endl;
        return false;
    }
    if (year > 2025 || year <= 1947)
    {
        // cout << "Invalid Year:" << endl;
        return false;
    }
    if (year > 2025 ||
        (year == 2025 && month > 6) ||
        (year == 2025 && month == 6 && day > 4))
    {
        // cout << "Invalid Date:" << endl;
        return false;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        if (day > 30)
        {
            // cout << "Invalid Date:" << endl;
            return false;
        }
    }
    if (month == 2)
    {
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        {
            if (day > 29)
            {
                // cout << "Invalid Date:" << endl;
                return false;
            }
        }
        else
        {
            if (day > 28)
            {
                // cout << "Invalid Date:" << endl;
                return false;
            }
        }
    }
    return true;
}
bool dobCombination(const string &DOB, const string &pin)
{
    string ddmm = DOB.substr(0, 2) + DOB.substr(3, 2);
    string mmdd = DOB.substr(3, 2) + DOB.substr(0, 2);
    string yxmm = DOB.substr(6, 2) + DOB.substr(3, 2); // year first two numbers
    string yymm = DOB.substr(8, 2) + DOB.substr(3, 2); // year last two numbers
    string ddyx = DOB.substr(0, 2) + DOB.substr(6, 2); // year first two numbers
    string ddyy = DOB.substr(0, 2) + DOB.substr(8, 2); // year last two numbers
    string yxdd = DOB.substr(6, 2) + DOB.substr(0, 2); // year first two numbers
    string yydd = DOB.substr(8, 2) + DOB.substr(0, 2); // year last two numbers
    if (pin == ddmm || pin == mmdd || pin == yxmm || pin == yymm || pin == ddyx || pin == ddyy || pin == yxdd || pin == yydd)
    {
        // cout << "Strength:Weak" << endl;
        return false;
    }
    // else{
    //     cout<<"Strength:Strong"<<endl;
    // }
    return true;
}
bool dobCombinationNewPin(const string &DOB, const string &pin)
{
    string dd = DOB.substr(0, 2);
    string mm = DOB.substr(3, 2);
    string yyyy = DOB.substr(6, 4);
    string yx = DOB.substr(6, 2); // first 2 of year
    string yy = DOB.substr(8, 2); // last 2 of year
    vector<string> combinations = {dd + mm + yx, dd + mm + yy, mm + dd + yx, mm + dd + yy, yy + mm + dd, yx + mm + dd, yy + dd + mm, yx + dd + mm, mm + yy + dd, mm + yx + dd, dd + yy + mm, dd + yx + mm};
    for (auto it : combinations)
    {
        if (pin == it)
        {
            // cout<<"Weak"<<endl;
            return false;
        }
    }
    //    cout<<"Strong"<<endl;
    return true;
}
void runTestCase(int testCaseNumber, const string &name, string dob, string spouseDob, string anniversary, const string &pin4, const string &pin6, MPIN &password)
{
    vector<string> reasons;
    bool hasFormatError = false;

    // Validate DOB
    if (!calendar(dob))
    {
        reasons.push_back("Invalid DOB format(DD/MM/YYYY i.e. slash'/' must be include)");
        hasFormatError = true;
    }
    // Validate Spouse DOB
    if (!calendar(spouseDob))
    {
        reasons.push_back("Invalid Spouse DOB format(DD/MM/YYYY i.e. slash'/' must be include)");
        hasFormatError = true;
    }
    // Validate Anniversary
    if (!calendar(anniversary))
    {
        reasons.push_back("Invalid Anniversary Date format(DD/MM/YYYY i.e. slash'/' must be include)");
        hasFormatError = true;
    }
    // Validate PIN4
    if (!password.isValidPIN(pin4))
    {
        reasons.push_back("Invalid 4-digit PIN format");
        hasFormatError = true;
    }
    // Validate PIN6
    if (!password.isValidNewPin(pin6))
    {
        reasons.push_back("Invalid 6-digit PIN format");
        hasFormatError = true;
    }

    if (!hasFormatError)
    {
        // Check logic only if no format error
        if (!dobCombination(dob, pin4))
            reasons.push_back("DEMOGRAPHIC_DOB_SELF(4-Digit Pin)");
        if (!dobCombination(spouseDob, pin4))
            reasons.push_back("DEMOGRAPHIC_DOB_SPOUSE(4-Digit Pin)");
        if (!dobCombination(anniversary, pin4))
            reasons.push_back("DEMOGRAPHIC_ANNIVERSARY(4-Digit Pin)");

        if (!dobCombinationNewPin(dob, pin6))
            reasons.push_back("DEMOGRAPHIC_DOB_SELF(6-Digit Pin)");
        if (!dobCombinationNewPin(spouseDob, pin6))
            reasons.push_back("DEMOGRAPHIC_DOB_SPOUSE(6-Digit Pin)");
        if (!dobCombinationNewPin(anniversary, pin6))
            reasons.push_back("DEMOGRAPHIC_ANNIVERSARY(6-Digit Pin)");
    }
    if (password.isCommon(pin4))
        reasons.push_back("COMMONLY_USED(4-Digit Pin)");
    if (password.isCommon(pin6))
        reasons.push_back("COMMONLY_USED(6-Digit Pin)");

    cout << "TestCase #" << testCaseNumber << " (" << name << "): ";
    if (reasons.empty())
    {
        cout << "Strength: STRONG\n";
    }
    else
    {
        cout << "Strength: WEAK\nReasons: ";
        for (const auto &r : reasons)
            cout << r << " ";
        cout << "\n";
    }
}

int main()
{
    MPIN password;
    ifstream fin("testcases.csv");
    if (!fin.is_open())
    {
        cout << "Failed to open testcases.csv file\n";
        return 1;
    }

    string line;

    if (!getline(fin, line))
    {
        cout << "File is empty\n";
        return 1;
    }

    int testCaseNo = 0;

    while (getline(fin, line))
    {
        testCaseNo++;
        stringstream ss(line);
        vector<string> tokens;
        string token;

        while (getline(ss, token, ','))
            tokens.push_back(token);

        if (tokens.size() != 7)
        {
            cout << "TestCase #" << testCaseNo << ": Invalid input format (expected 7 fields)\n";
            continue;
        }

        // Validating numeric field before stoi
        try
        {
            int inputTestCaseNo = stoi(tokens[0]);
        }
        catch (const std::invalid_argument &e)
        {
            cout << "TestCase #" << testCaseNo << ": Invalid test case number: " << tokens[0] << "\n";
            continue;
        }
        catch (const std::out_of_range &e)
        {
            cout << "TestCase #" << testCaseNo << ": Test case number out of range: " << tokens[0] << "\n";
            continue;
        }

        string name = tokens[1];
        string DOB = tokens[2];
        string SpouseDOB = tokens[3];
        string Anniversary = tokens[4];
        string pin4 = tokens[5];
        string pin6 = tokens[6];

        runTestCase(testCaseNo, name, DOB, SpouseDOB, Anniversary, pin4, pin6, password);
        cout << "\n";
    }

    fin.close();
    return 0;
}
