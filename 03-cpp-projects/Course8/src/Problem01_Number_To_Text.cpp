//
// Created by User on 13/12/26.
//
#include <iostream>
#include <string>
using namespace std;

string numberToText(int number) {
    if (number == 0)
        return "";

    if (number >= 1 && number <= 19) {
        string arr[] = {
            "", "One","Two","Three","Four","Five","Six","Seven",
            "Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen"
            ,"Fifteen","Sixteen","Seventeen","Eighteen","Nineteen"
        };
        return arr[number ] + " ";
    }

    if (number >= 20 && number < 100) {
        string arr[] = {"", "", "Twenty","Thirty","Forty","Fifty",
            "Sixty","Seventy","Eighty","Ninety" };
        return arr[number / 10] + " " + numberToText(number % 10);
    }

    if (number >= 100 && number < 200) {
        return "One Hundred " + numberToText(number % 100);
    }

    if (number >= 200 && number < 1000) {
        numberToText(number / 100) + " Hundreds " + numberToText(number % 100);
    }

    if (number >= 1000 && number <= 1999) {
        return "One Thousand " + numberToText(number % 1000);
    }

    if (number >= 2000 && number <= 999999) {
        return numberToText(number / 1000) + "Thousand " + numberToText(number % 1000);
    }

    if (number >= 1000000 && number <= 1999999) {
        return "One Million" + numberToText(number % 1000000);
    }

    if (number >= 2000000 && number <= 999999999) {
        return numberToText(number / 1000000) + "Millions " + numberToText(number % 1000000);
    }

    if (number >= 1000000000 && number < 1999999999) {
        return "One Billion " + numberToText(number % 1000000000);
    }

    else {
        return numberToText(number / 1000000000) + "Billions" + numberToText(number & 1000000000);
    }
}

int ReadNumber() {
    int number = 0;
    cout << "Enter a Number? ";
    cin >> number;
    return number;
}

int main() {
    int number = ReadNumber();
    cout << numberToText(number);
    return 0;
}