
#include <iostream>
#include <vector>   // inevitable for using vectors.
#include <fstream>   // for dealing with files.
#include <string>   // for using getline()
using namespace std;

/*

   You have a .txt file already existing in your system:

 ┌──────────────────────────────────────────────────────────────────────────────┐
 │ clients.txt                                                                  │
 ├──────────────────────────────────────────────────────────────────────────────┤
 │                                                                              │
 │ 145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//116000                  │
 │ 65A3//#//5711//#//Ada Nissan//#//519-744-3298//#//189345.000000              │
 │ 6T1//#//6711//#//Mohammad Hadhood//#//521-890-4399//#//45000.000000          │
 │                                                                              │
 └──────────────────────────────────────────────────────────────────────────────┘

 Problem 51:

 Write a program to Update client by AccountNumber:



 Example 1: Client Found                              Example 2: Client Not Found

 Please enter AccountNumber? 145A                     Please enter AccountNumber? B33

 The following are the client details:                Client with Account Number (B33) Not Found!

 Accout Number:  145A
 Pin Code      : 1234
 Name          : Ahmad El-Aina
 Phone         : 514-707-1244
 Account Balance: 116000

 Are you sure you want update this client? y/n ? Y

 Enter PinCode? 4444
 Enter Name? Omar Hamed
 Enter Phone? 8177172
 Enter AccountBalance? 4000

 Client Updated Successfully in File.

*/



// Solution: Update client = Update Client Record DataLine IN FILE.

const string FileName = "clients.txt";

// The first to have in mind: Code the enum part, then the structure, then "load the datalines from the file to the vector" which is before ta2ta2 wa salamu alaykum

enum enYesOrNo { Yes = 'Y', yes = 'y', No = 'N', no = 'n' };
// so far, only an enum user-defined data type has been created and nothing more.


struct stClientInfo
{
    string AccountNumber;
    string PinCode;
    string name;
    string PhoneNumber;
    double balance;
};
// so far, only a structure user-defined data type has been created and nothing more.
// the next natural step is declaring a variable of this structure user-defined data type
// BUT the main question is:
//
// Where to declare this variable ?
// 
// - If it's going to be initialized directly, then do it inside MAIN()
// - If it's going to be initialized via reading user-input, then declare it inside a reading procedure
//   of this structure user-defined data type, that returns the variable
// 
// Since it's neither of these two, because the values of these member variables already exist in the .txt file
// then continue with the rhythm of coding and eventually you'll encounter the step of declaring the variable of the
// structure user-defined data type.
//
//



vector<string> SplitDataLineToVector(string line, string delimiter = "//#//")  // 'line' is passed by value as we'll continuously erase() from it.
{ // notice the optiona parameter as "//#//" is the delimiter expected to be in file and it indeed is !. If it happens to be different
    // then pass the diff. value o the delimiter as argument in the callingt function !

    vector<string> vWords;   // what's returned.

    size_t pos = 0; // goes hand in hand with the delimiter.
    string sWord;  // goes hand in hand with the delimiter.

    while ((pos = line.find(delimiter)) != string::npos)     // if the delimiter index is found (= delimiter is found), then while becomes "true". If it is not, then find() returns a very large number that would be stored in npos and thus "false" is returned.
    {
        // since index is found, then take a substring from 0 and including the word WITHOUT the delimiter entrailing it.
        sWord = line.substr(0, pos); // ready to be processed.

        if (sWord != "")  // before processing, we make sure that an ACTUAL word is stored // as long as the word has an ACTUAL value
        {
            vWords.push_back(sWord);
        }

        line.erase(0, pos + delimiter.length());  // after procesing is done, erase from index 0 and including the processed word PLUS the delimiter coming after it.
    }

    // Now, we'l reach a point after we keep on erasing() that the string 'line' only contains one word
    // which is not normally entrailed by the delimiter. This means that the while statement would return false
    // and that this final word is not processed (in this particular case, added to the vector)
    // to overcome this issue:
    if (line != "")  // as long line contains an ACTUAL word
    {
        vWords.push_back(line);
    }

    return vWords;
}




stClientInfo CreateRecordClientInfo(const vector<string>& vWords)   // pass by constant reference.
{
    stClientInfo ClientInfo;  // finally the natural step of creating a variable of the structure user-defined data type is done.

    ClientInfo.AccountNumber = vWords[0];
    ClientInfo.PinCode = vWords[1];
    ClientInfo.name = vWords[2];
    ClientInfo.PhoneNumber = vWords[3];
    ClientInfo.balance = stod(vWords[4]);    //This vector vWords element representing balance amount is stored as string. 
    // convert it to double since 'balance' is declared as double.

    return ClientInfo;
}





stClientInfo ConvertDataLineToRecord(const string& line)  // pass by constant reference.
{
    // reminder, this is the dataline :   "145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//116000"
    stClientInfo ClientInfo;    // what's returned.

    vector<string> vWords = SplitDataLineToVector(line);   // important to mention that the naming 'vWOrds' is essential in the mental model.

    return CreateRecordClientInfo(vWords);

}





vector<stClientInfo> LoadDataLinesFromFileToVector(const string& FileName) // pass by constant reference.
{
    vector<stClientInfo> vRecordsCLient; // what's returned

    fstream file;

    file.open(FileName, ios::in);  // open the file "clients.txt" in reading mode.

    if (file.is_open())   // always check that the file is already open before proceeding to the next step.
    {
        string line; // ALWAYS this step for reading

        stClientInfo ClientInfoRecord; // added when needed.

        while (getline(file, line))     // Reminder that 'line' stores a value such as "145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//116000"
        {
            // So for each value of line, I need to convert it to a record before pushing it to the vector declared above:
            ClientInfoRecord = ConvertDataLineToRecord(line);

            vRecordsCLient.push_back(ClientInfoRecord);
        }

        file.close();
    }

    return vRecordsCLient;
}






string ReadStringValue(const string& message)   // pass by constant reference
{
    string value;   // what's returned.

    cout << message;
    getline(cin >> ws, value);   // the portion 'cin >>ws' is our new addition that makes us dispense away with using the cin.ignore() which is lengthy.
    cout << endl;

    return value;
}




bool ValidateStringInRange(const string& value, size_t MinNumOfCharacters, size_t MaxNumOfCharacters)   // pass by const. ref. since "value" will only be used to validation against the range. Hence, no need to pass it by value so that a new space memory is created just to compare it.
{
    size_t InputLength = value.length();

    return (MinNumOfCharacters <= InputLength && InputLength <= MaxNumOfCharacters);
}




string ReadStringInRange(const string& message, size_t MinNumOfCharacters, size_t MaxNumOfCharacters)  // pass by const. ref.  // ranges ALWAYS passed by value (I'd say except for when the data type occupies large space in memory such as the case for int , double, etc.)
{
    string value;   // what's returned.

    do
    {
        value = ReadStringValue(message);  // to be IMMEDIATELY validated against the range, in the while condition.

    } while (!ValidateStringInRange(value, MinNumOfCharacters, MaxNumOfCharacters));

    return value;

    // The above block of code is to be composd line by line and at thenend, implement all the functions above.
}




bool IsAccountNumberFound(const string& AccountNumber, const vector<stClientInfo>& vRecordsClientInfo, stClientInfo& FoundRecord)  // you HAVE to pass "FoundRecord" by ref. so it's initialized in MAIN().
{
    for (const stClientInfo& RecordClientInfo : vRecordsClientInfo)  // by cosnt. ref. to the vector in main()
    {
        if (RecordClientInfo.AccountNumber == AccountNumber)
        {
            FoundRecord = RecordClientInfo; // 1st return 
            return true;                    // 2nd return.
        }
    }

    return false;
}




void PrintClientRecord(const stClientInfo& FoundRecord)
{
    cout << "The following are the client details: \n";

    cout << "Account Number: " << FoundRecord.AccountNumber << endl;
    cout << "Pin Code: " << FoundRecord.PinCode << endl;
    cout << "Name: " << FoundRecord.name << endl;
    cout << "Phone Number: " << FoundRecord.PhoneNumber << endl;
    cout << "Account Balance: " << FoundRecord.balance << endl;
}



char ReadCharacterValue(const string& message)
{
    char character; // wht's returned.

    cout << message;
    cin >> character;    // notice that getline() is ONLY for strings.
    cout << endl;

    return character;
}



bool ValidateCharacterValue(const char& character) // pass by const. ref. since 'character' is ONLY used for validation against the range 
{
    return (character == 'Y' || character == 'y' || character == 'N' || character == 'n');
}




char ReadCharacter(const string& message)
{
    char character;  // what's returned.

    do
    {
        character = ReadCharacterValue(message);  // 'character' is to be IMMEDIATELY validated against the range, in the while condition

    } while (!ValidateCharacterValue(character));  // do NOT forget the ! sign.

    return character;

    // the above lines of code are to be sequentially composed line by line
    // and at the end, implement the functions above.
}




enYesOrNo CastToEnumFromCharacter(const char& response)
{
    return (enYesOrNo)response;
}




void UpdateClientRecordInVector(const stClientInfo& FoundRecord, vector<stClientInfo>& vRecordsClientInfo) // vctor passed by refeence as we are making changes to it.
{
    for (stClientInfo& RecordClientInfo : vRecordsClientInfo)  // pass by refence ONLY; to update the member variables inside the record.
    {
        if (RecordClientInfo.AccountNumber == FoundRecord.AccountNumber)  // pay attention !value to the right of the operand is the account number entered.
        {
            cout << "\nEnter Pin Code: ";
            getline(cin >> ws, RecordClientInfo.PinCode);

            cout << "Enter Name: ";
            getline(cin >> ws, RecordClientInfo.name);

            cout << "Enter Phone Number: ";
            getline(cin >> ws, RecordClientInfo.PhoneNumber);

            cout << "Enter Balance: ";
            cin >> RecordClientInfo.balance;    // because 'balance' is double.

            break;  // important for a speedy program (no need to go through the rest of the records once the target record to update is found)

            /*  LMAO at this:
            cout << "\nEnter Pin Code: " << RecordClientInfo.PinCode << endl;
            cout << "Enter Name: " << RecordClientInfo.name << endl;
            cout << "Enter Phone Number: " << RecordClientInfo.PhoneNumber << endl;
            cout << "Enter Balance: " << to_string(RecordClientInfo.balance) << endl;
            */

        }
    }
}




string ConvertRecordToDataLine(const stClientInfo& RecordClientInfo, const string& delimiter = "//#//")  // noteice the optional parameter.
{
    string DataLine;

    DataLine += RecordClientInfo.AccountNumber + delimiter;
    DataLine += RecordClientInfo.PinCode + delimiter;
    DataLine += RecordClientInfo.name + delimiter;
    DataLine += RecordClientInfo.PhoneNumber + delimiter;
    DataLine += to_string(RecordClientInfo.balance);   // ensure that to_stirng is in the mental model

    return DataLine;
}

void SaveVectorElementstoFile(const string& FileName, const vector<stClientInfo>& vRecordsClientInfo)
{
    fstream file;

    file.open(FileName, ios::out); // in write-mode.

    if (file.is_open())
    {
        for (const stClientInfo& RecordClientInfo : vRecordsClientInfo)
        {
            file << ConvertRecordToDataLine(RecordClientInfo) << endl;
        }

        file.close(); // IMMEDIATELY close the file as soon as you are down writing/ reading  to/from it.
    }
}


void ProcessEnumResponse(const enYesOrNo& EnumResponse, const stClientInfo& FoundRecord, vector<stClientInfo>& vRecordsClientInfo)  // vector passed by reference, as you want to make changes on it.
{
    switch (EnumResponse)
    {
    case enYesOrNo::Yes:
    case enYesOrNo::yes:

        UpdateClientRecordInVector(FoundRecord, vRecordsClientInfo);
        SaveVectorElementstoFile(FileName, vRecordsClientInfo);

        // you can not refresh he vector of the loaded datalines from file to vector in here as doing so produces a vector whose scope is only this procdure

        break;                 // essential to overcome any break thorugh behavior

    case enYesOrNo::No:
    case enYesOrNo::no:

        break; // If you do not include it, then when the user enters No/n, the default message is printed to the screen

    default:
        cout << "Variable EnumResponse contains some unexpected value. \n";

    }
}


void UpdateClientRecordDataLineInFileByUniqueIdentifier(const string& AccountNumber, vector<stClientInfo>& vRecordsClientInfo) // pass vector by ref. as ultimately we'll update a record inside it
{
    stClientInfo FoundRecord; // and this is why we declared this.

    if (IsAccountNumberFound(AccountNumber, vRecordsClientInfo, FoundRecord))
    {
        PrintClientRecord(FoundRecord);


        // code for user response:
        char response = ReadCharacter("\nAre you sure you want update this client? (y/n): ");  //validation makes sure  only y or Y or n or N ae stored

        enYesOrNo EnumResponse = CastToEnumFromCharacter(response);  // for example, 'y' becomes of enYesOrNo data type.
        ProcessEnumResponse(EnumResponse, FoundRecord, vRecordsClientInfo);

        // Below: Even though it's NOT required in this program, I will refresh the original loaded datalines from the file to the vector:
        vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);


    }

    else
    {
        cout << "Client with Account Number(" << AccountNumber << ") Not Found! \n";
    }

}


int main()
{
    // Since we are given a .txt file already populated with data lines, 
    // then we IMMEDIATELY "load these datalines" from the file and to the vector" which is  قبل حتى طأطأ و السلام عليكم

    vector<stClientInfo> vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName); // // important to mention that the naming 'vRecord..' is essential in the mental model. Just to immediately remember that it contains the loaded datalines from the file to the vector (miuns the delimiter off course).
    /*                             |
                                   |---->   // added at the very end, after finishing typing the "return" keyword of the impe,menting function. */


    size_t MinNumOfCharacters = 2;
    size_t MaxNumOfCharacters = 15;

    string AccountNumber = ReadStringInRange("Please enter AccountNumber: ", MinNumOfCharacters, MaxNumOfCharacters);
    /*              |
                    |--->    // added at the very end, after finishing typing the "return" keyword of the implementing function. */


                    // Below- Not only we want the function to return true/ false, but ALSO to return the record in which the accountNumber was found. 
                    // Not doing so is unoptimal as it will force us to interate again for the 2nd time to do that.

    UpdateClientRecordDataLineInFileByUniqueIdentifier(AccountNumber, vRecordsClientInfo); // The 'Account Number' is the unique identifiter in this case.
    // MAKE SURE that the   if (IsAccountNumberFound())  is inside this utility. This is important.


    return 0;
}

