#include <iostream>
using std::cin;
using std::cout;

int doubleDigitValue(int digit)
{
    int doubledDigit = digit * 2;
    int sum;
    if (doubledDigit >= 10)
        sum = 1 + doubledDigit % 10;
    else
        sum = doubledDigit;
    return sum;
}

int countPosNeg()
{
    int number;
    int posCount = 0;
    int negCount = 0;

    cout << "Please enter 10 integers, which can be positive or negative.\n";

    for (int i = 0; i < 10; i++)
    {
        cin >> number;
        if (number >= 0)
            posCount++;
        else
            negCount++;
    }

    cout << "Thank you! Do you want the (p)ositive count or (n)egative? ";
    char choice;
    cin >> choice;

    if (choice == 'p')
    {
        cout << "You entered " << posCount << " positive numbers.\n";
        return posCount;
    }
    if (choice == 'n')
    {
        cout << "You entered " << negCount << " negative numbers.\n";
        return negCount;
    }
    return posCount + negCount;
}

bool luhnChecksum()
{
    char digit;
    int position = 1;
    int oddLengthChecksum = 0;
    int evenLengthChecksum = 0;

    // Get a number from the user
    cout << "Please enter a number to check: ";
    digit = cin.get();
    while (digit != 10) // 10 is endline char on my system
    {
        // Double every other digit, add up values of individual digits
        if (position % 2 == 0)
        {
            evenLengthChecksum += digit - '0';
            oddLengthChecksum += doubleDigitValue(digit - '0');
        }
        else
        {
            oddLengthChecksum += digit - '0';
            evenLengthChecksum += doubleDigitValue(digit - '0');
        }
        digit = cin.get();
        position++;
    }
    // Was number odd or even length?
    int checksum;
    if ((position - 1) % 2 == 0)
    {
        checksum = evenLengthChecksum;
    }
    else
    {
        checksum = oddLengthChecksum;
    }

    cout << "Checksum calculated was " << checksum << "\n";

    bool isValid = (checksum % 10 == 0);

    cout << "Number entered ";
    if (isValid)
        cout << "IS ";
    else
        cout << "IS NOT ";
    cout << "valid.\n";

    return isValid;
}

int main()
{

    luhnChecksum();

    return 0;
}
