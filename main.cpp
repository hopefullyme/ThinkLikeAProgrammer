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

enum modeType
{
    UPPER,
    LOWER,
    PUNC
};

char decodeOneNumber(int number, modeType mode)
{
    char outputChar;
    switch (mode)
    {
    case UPPER:
        outputChar = number + 'A' - 1;
        break;

    case LOWER:
        outputChar = number + 'a' - 1;
        break;
    case PUNC:
        switch (number)
        {
        case 1:
            outputChar = '!';
            break;
        case 2:
            outputChar = '?';
            break;
        case 3:
            outputChar = ',';
            break;
        case 4:
            outputChar = '.';
            break;
        case 5:
            outputChar = ' ';
            break;
        case 6:
            outputChar = ';';
            break;
        case 7:
            outputChar = '"';
            break;
        case 8:
            outputChar = '\'';
            break;

            break;
        }
    }
    return outputChar;
}

int readNums()
{
    modeType currMode = UPPER;
    cout << "Enter a comma-separated list of numbers: ";
    char digit;
    do
    {
        digit = cin.get();
        int number = (digit - '0');
        digit = cin.get();

        while (digit != ',' && digit != 10) // EOL
        {
            number *= 10;
            number += digit - '0';
            digit = cin.get();
        }
        // Use number here
        int moddedNumber;
        if (currMode == PUNC)
        {
            moddedNumber = number % 9;
        }
        else
        {
            moddedNumber = number % 27;
        }
        if (moddedNumber == 0)
        {
            switch (currMode)
            {
            case UPPER:
                currMode = LOWER;
                break;
            case LOWER:
                currMode = PUNC;
                break;
            case PUNC:
                currMode = UPPER;
                break;
            }
            continue;
        }
        cout << decodeOneNumber(moddedNumber, currMode);

    } while (digit != 10);
    cout << "\n";
    return 0;
}

int main()
{

    readNums();

    return 0;
}
