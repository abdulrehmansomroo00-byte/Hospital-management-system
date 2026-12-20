// Functions that ask the user for a value and keep asking until it is valid.
// When a record is being updated, the old value is shown in [ ] and pressing
// Enter keeps it. Example:   Age [29]:
#pragma once
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

// A number that has not been entered yet. Example: the age of a new patient.
const int NOT_SET = -1;
const int BIGGEST_NUMBER = 2000000000;

// ---------- Converting text ----------

// "25" gives true and number = 25. "25abc" gives false.
bool toInt(const string& text, int& number)
{
    stringstream ss(text);
    char extra;
    return (ss >> number) && !(ss >> extra);
}

bool toDouble(const string& text, double& number)
{
    stringstream ss(text);
    char extra;
    return (ss >> number) && !(ss >> extra);
}

// 22.5 gives "22.50"
string moneyText(double amount)
{
    stringstream ss;
    ss << fixed << setprecision(2) << amount;
    return ss.str();
}

string toLowerCase(string text)
{
    for (char& letter : text)
        letter = tolower(letter);
    return text;
}

// ---------- Dates and times ----------

int daysInMonth(int month, int year)
{
    if (month == 2)
    {
        bool leapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        return leapYear ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11)
        return 30;
    return 31;
}

// "2026-12-20" is valid. "2026-02-30" and "20-12-2026" are not.
bool isValidDate(const string& date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    int year, month, day;
    if (!toInt(date.substr(0, 4), year) || !toInt(date.substr(5, 2), month) || !toInt(date.substr(8, 2), day))
        return false;

    return year >= 1900 && month >= 1 && month <= 12 && day >= 1 && day <= daysInMonth(month, year);
}

// "09:30" is valid. "9:30" and "25:00" are not.
bool isValidTime(const string& time)
{
    if (time.size() != 5 || time[2] != ':')
        return false;

    int hour, minute;
    if (!toInt(time.substr(0, 2), hour) || !toInt(time.substr(3, 2), minute))
        return false;

    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

// Gives today's date like "2026-12-20". Dates written this way can be
// compared as text: "2025-01-01" < "2026-12-20".
string todayDate()
{
    time_t now = time(nullptr);
    char text[11];
    strftime(text, sizeof(text), "%Y-%m-%d", localtime(&now));
    return text;
}

// ---------- Asking the user ----------

string readLine(const string& prompt)
{
    cout << prompt;
    string line;

    // The input is closed (for example Ctrl+D), so there is nothing left to
    // ask. Every change was already saved when it was made.
    if (!getline(cin, line))
    {
        cout << "\nInput closed. Goodbye.\n";
        exit(0);
    }
    return line;
}

string readText(const string& label, const string& oldValue = "")
{
    string prompt = label;
    if (oldValue != "")
        prompt += " [" + oldValue + "]";
    prompt += ": ";

    while (true)
    {
        string value = readLine(prompt);
        if (value != "")
            return value;
        if (oldValue != "")
            return oldValue;
        cout << "This cannot be empty.\n";
    }
}

int readInt(const string& label, int smallest, int biggest, int oldValue = NOT_SET)
{
    string oldText = (oldValue == NOT_SET) ? "" : to_string(oldValue);

    while (true)
    {
        int number;
        if (toInt(readText(label, oldText), number) && number >= smallest && number <= biggest)
            return number;
        cout << "Enter a number from " << smallest << " to " << biggest << ".\n";
    }
}

double readPrice(const string& label, double oldValue = NOT_SET)
{
    string oldText = (oldValue == NOT_SET) ? "" : moneyText(oldValue);

    while (true)
    {
        double price;
        if (toDouble(readText(label, oldText), price) && price >= 0)
            return price;
        cout << "Enter an amount like 250 or 99.50.\n";
    }
}

string readDate(const string& label, const string& oldValue = "")
{
    while (true)
    {
        string date = readText(label + " (YYYY-MM-DD)", oldValue);
        if (isValidDate(date))
            return date;
        cout << "Enter a real date like 2026-12-20.\n";
    }
}

string readTime(const string& label, const string& oldValue = "")
{
    while (true)
    {
        string time = readText(label + " (HH:MM)", oldValue);
        if (isValidTime(time))
            return time;
        cout << "Enter a time like 09:30 or 14:00.\n";
    }
}

// Shows a numbered list and returns the chosen text.
// Example: readOption("Status", {"Paid", "Unpaid"}) returns "Paid" for 1.
string readOption(const string& label, const vector<string>& options, const string& oldValue = "")
{
    for (size_t i = 0; i < options.size(); i++)
        cout << "  " << i + 1 << ". " << options[i] << "\n";

    while (true)
    {
        string answer = readText(label + " (number)", oldValue);
        if (answer == oldValue)
            return oldValue;

        int number;
        if (toInt(answer, number) && number >= 1 && number <= (int)options.size())
            return options[number - 1];
        cout << "Choose a number from the list.\n";
    }
}
