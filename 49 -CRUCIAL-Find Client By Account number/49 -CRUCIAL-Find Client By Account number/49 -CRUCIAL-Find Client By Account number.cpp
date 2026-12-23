
#include <iostream>
#include <vector>   // inevitable for using vectors.
#include <fstream> // for handling files.
#include <string>  // to user .getline() method.
using namespace std;

// SEPARATE NOTE: This example is marked is CRUCIAL simply because, IN THIS SPECIFIC EXAMPLE,
//  we will need to return '2 things' ( it shows the equivalent of doing such thing, since a function can
// ONLY return ONE thing ONLY.


/*
 Problem #49:

 You have a .txt file already existing in your system:

 ┌──────────────────────────────────────────────────────────────────────────────┐
 │ clients.txt                                                                  │
 ├──────────────────────────────────────────────────────────────────────────────┤
 │                                                                              │
 │ 145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000           │
 │ 65A3//#//5711//#//Ada Nissan//#//519-744-3298//#//189345.000000              │
 │ 6T1//#//6711//#//Mohammad Hadhood//#//521-890-4399//#//45000.000000          │
 │                                                                              │
 └──────────────────────────────────────────────────────────────────────────────┘

 Write a program to find client by AccountNumber and print it to the screen:


 Example 1: Where Client is Found                 Example  2: Where Client is Not Found
 ********************************                 *************************************

 Please enter AccountNumber?: A150                Please enter AccountNumber?: B33

 The following are the client details:            Client with Account Number (B33) Not Found!

 Account Number: A150
 Pin Code      : 1234
 Name          : Mohammed Abu-Hadhoud
 Phone         : 093938838
 Account Balance: 9000


*/

/*
 Solution: (re-iteration of the mental model: .You have a text file populated with datalines.

 the first instinct is to "load these datalines from file and to vector      قبل حتى طأطأ و السلام عليكم
 where each line represents a record (minus the delimiter off course) in the vector.

 This is done using LoadDataLinesFromFileToVector()
 But first, start by coding the structure portion of the code
 (with the additional note that, since the values of the member variables are already given in the file,
 then you neither declare the structure user-defined data type inside main(), nor in a reading function of the structure user-defined data type
 that returns such variable.
 therefore, you continue to code 'normally' and the time will 'naturally' come where you declare a variable odf the structure user-defined data type.
 */


const string FileName = "clients.txt";

struct stClientInfo
{
    string AccountNumber;
    string PinCode;
    string Name;
    string PhoneNumber;
    double balance;
};


vector<string> SplitStringIntoVector(string line, const string& delimiter)  // passing 'line' by value as we are going to repeatedly erase from it.
{
    vector<string> vWords;

    short pos = 0; // goes hand in hand with the delimiter.
    string sWord;  // goes hand in had with the delimiter.

    while ((pos = line.find(delimiter)) != string::npos)  // evaluates to true when the index of the delimiter is found (= when the delimiter is found)
    {
        // so in this case, take a substring from 0 and the word WITHOUT the delimiter that entrails it.
        sWord = line.substr(0, pos);

        // now, we process this word
        if (sWord != "")  // just a quick check before processing to ensure that sWord stores an ACTUAL word.
        {
            vWords.push_back(sWord);
        }

        // as soon as we finish processing, we're going to erase from index 0 and including the word PLUS the delimiter that enrails it (comes after it)
        line.erase(0, pos + delimiter.length());

    }
    // now, we'll keep on erasing to the point where the string 'line' ONLY contains one word,
    // that is NORMALLY not followed by any delimiter. It ensues that, the while loop returns false
    // this means that the last word will not be stored inside 'sWord' so that it could be processed further to be pushed into the vector.
    // to overcome that:

    if (line != "") // as long as the string contains an ACTUAL WORD,then process it immeidately
    {
        vWords.push_back(line);
    }

    return vWords;
}



stClientInfo CreateRecord(const vector<string>& vWords)   //pass by constant reference
{
    stClientInfo ClientInfo; // finally the next natural step of declaring a variable of the structure user-defined fata type.

    ClientInfo.AccountNumber = vWords[0];
    ClientInfo.PinCode = vWords[1];
    ClientInfo.Name = vWords[2];
    ClientInfo.PhoneNumber = vWords[3];
    ClientInfo.balance = stod(vWords[4]);// vWords[4] = "1760.5" for example, where balance is declared as 'double'.

    return ClientInfo;
}


stClientInfo ConvertDataLineToRecord(const string& line, const string& delimiter = "//#//") // notice the optional parameter as it is EXPECTED for the delimiter to be //#// in the file and it happens to be the case. if the delimiter in the file has a different value, then simly keep the optional parameter as it as and in the callingt function, pass a second argument that is the value of the delimiter with the different value
{
    vector<string> vWords = SplitStringIntoVector(line, delimiter);  // examine the name 'vWOrds' in the mental model
    /*                   |
                         |---- > // added at the very end after finishing typing the "return" keywpord of the implementing function */

                         // The vector variable 'vWords' is now initialized with words (or pieces of data each dataline in .txt. file is composed of, minus the //#// delimiter)
    return CreateRecord(vWords);

}



vector<stClientInfo> LoadDataFromFileToVector(const string& FileName)
{
    vector<stClientInfo> vClientRecords;  // what's returned.

    fstream file;

    file.open(FileName, ios::in); // opening the 'client.txt' file in reading mode.

    if (file.is_open())   // a standard procedure to ensure that the file is already open before proceeding any further //add to mental model, is the file object has the CURRENT internal state representation of "client.txt" being open.
    {
        string line; // ALWAYS have this step for the reading mode. // It stores each line of code that will be processed.
        stClientInfo ClientInfo; // was added later, when it was needed.

        while (getline(file, line))  // you've to pass the 1st argument as the object as it has the internal state representation of the file being open NOW.
        {
            ClientInfo = ConvertDataLineToRecord(line);

            vClientRecords.push_back(ClientInfo);
        }

        file.close();   // IMMEDIATELY  close the file as soon as you finish reading/ writing ..from/to it.
    }

    return vClientRecords;
}


string ReadStringValue(const string& message)
{
    string value;  // waht's returned.

    cout << message;
    getline(cin >> ws, value);
    cout << endl;

    return value;
}

bool ValidateAccountNumberInRange(const string& value, size_t& MinCharacters, size_t& MaxCharacters)  // 'value' is passed by const. ref. since it will ONLY be used for comparison against the range in the while condition ( no need to pass it by value where a new memory space for it is created just for comparison)
{
    size_t length = value.length();
    return (MinCharacters <= length && length <= MaxCharacters);
}


string ReadAccountNumberInRange(const string& message, size_t  MinCharacters, size_t MaxCharacters)  // pass by const. ref. // ranges ALWAYS passed by value.
{
    string value; // waht's returned.

    do
    {
        value = ReadStringValue(message); // 'value' is to be IMMEDIATELY validated against the range, in the while condition

    } while (!ValidateAccountNumberInRange(value, MinCharacters, MaxCharacters));

    return value;
}





bool IsClientFoundByAccountNumber(const string& AccountNumber, const vector<stClientInfo>& vClientRecords, stClientInfo& ClientInfo)
// pass 'ClientInfo' by ref so it is initialized inside MAIN() so we know which record contains the account number
// instead of looping again, inevitably (If you don't do that, then you will HAVE TO LOOP AGAIN in the printing procedure = UNOPTIMIZED code.
{
    for (const stClientInfo& ClientRecord : vClientRecords)  // anything after the : signifies a container that's a vector in this case.
    {
        if (ClientRecord.AccountNumber == AccountNumber)
        {
            ClientInfo = ClientRecord;   // another way of returning another value.
            return true;
        }
    }

    return false;
}


void PrintAccounDetails(const stClientInfo& ClientInfo)
{
    cout << "\nThe following are the client details: \n";


    cout << "\nAccount Number: " << ClientInfo.AccountNumber << endl;
    cout << "Pin Number: " << ClientInfo.PinCode << endl;
    cout << "Name: " << ClientInfo.Name << endl;
    cout << "Phone Number: " << ClientInfo.PhoneNumber << endl;
    cout << "Balance: " << to_string(ClientInfo.balance) << endl; // to display a double data type to the screen, convert it to string first.



}


int main()
{
    vector<stClientInfo> vClientRecords = LoadDataFromFileToVector(FileName); // add to mental model: that returns the vector of the structure user-defined data type as this is the goal.
    /*                             |
                                   |---- > // added at the very end, after finishing typing the "return" keyword of the implementing function. */

                                   //The vector variable 'vClientRecords' has been initialized with records ( = each record is a variable of the structure user-defined data type
                                   // that has member variables with values inside it).

    size_t MinCharacters = 2;
    size_t MaxCharacters = 12;

    string AccountNumber = ReadAccountNumberInRange("Please enter AccountNumber?: ", MinCharacters, MaxCharacters);
    /*           |
                 |---> // added at the very end after finishing reading the "return" keyword of the implementing function. */


    stClientInfo ClientInfo; // added when needed. 

    if (IsClientFoundByAccountNumber(AccountNumber, vClientRecords, ClientInfo))
    {
        PrintAccounDetails(ClientInfo);
    }

    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") Not Found!" << endl;
    }

    // This function does 2 things: 
    // 
    // 1- Not only it returns a boolean !
    // 2- but also, if it returns "true", then a record is also returned in which 'Account Number' is found.
    //    This is done by initializing the structure user-defined data type variable that's declared above the function
    //    and whose parameter is passed by reference in the implementation.
    //    (a function can return ONE thing ONLY).
    //
    return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Another way of solving it (= instructor's solution) COULD BE CONSIDERED more optimized in my opinion as it reduces the lines of code in MAIN()
// Have a look:
// where you include: LoadDataFromFileToVector() in the implementation of the  if statement instead of separately including in MAIN()
// Thus, improving readability:
// have a look at the MAIN():
/*
int main()
{

    size_t MinCharacters = 2;
    size_t MaxCharacters = 12;

    string AccountNumber = ReadAccountNumberInRange("Please enter AccountNumber?: ", MinCharacters, MaxCharacters);


    stClientInfo ClientInfo;

    if (IsClientFoundByAccountNumber(AccountNumber, ClientInfo))
    {
        PrintAccounDetails(ClientInfo);
    }

    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") Not Found!" << endl;
    }

    return 0;
}
*/

//// and this is the entire code according to the instructor's solution: 
//
//const string FileName = "clients.txt";
//
//struct stClientInfo
//{
//    string AccountNumber;
//    string PinCode;
//    string Name;
//    string PhoneNumber;
//    double balance;
//};
//
//
//vector<string> SplitStringIntoVector(string line, const string& delimiter)  // passing 'line' by value as we are going to repeatedly erase from it.
//{
//    vector<string> vWords;
//
//    short pos = 0; // goes hand in hand with the delimiter.
//    string sWord;  // goes hand in had with the delimiter.
//
//    while ((pos = line.find(delimiter)) != string::npos)  // evaluates to true when the index of the delimiter is found (= when the delimiter is found)
//    {
//        // so in this case, take a substring from 0 and the word WITHOUT the delimiter that entrails it.
//        sWord = line.substr(0, pos);
//
//        // now, we process this word
//        if (sWord != "")  // just a quick check before processing to ensure that sWord stores an ACTUAL word.
//        {
//            vWords.push_back(sWord);
//        }
//
//        // as soon as we finish processing, we're going to erase from index 0 and including the word PLUS the delimiter that enrails it (comes after it)
//        line.erase(0, pos + delimiter.length());
//
//    }
//    // now, we'll keep on erasing to the point where the string 'line' ONLY contains one word,
//    // that is NORMALLY not followed by any delimiter. It ensues that, the while loop returns false
//    // this means that the last word will not be stored inside 'sWord' so that it could be processed further to be pushed into the vector.
//    // to overcome that:
//
//    if (line != "") // as long as the string contains an ACTUAL WORD,then process it immeidately
//    {
//        vWords.push_back(line);
//    }
//
//    return vWords;
//}
//
//
//
//stClientInfo CreateRecord(const vector<string>& vWords)   //pass by constant reference
//{
//    stClientInfo ClientInfo; // finally the next natural step of declaring a variable of the structure user-defined fata type.
//
//    ClientInfo.AccountNumber = vWords[0];
//    ClientInfo.PinCode = vWords[1];
//    ClientInfo.Name = vWords[2];
//    ClientInfo.PhoneNumber = vWords[3];
//    ClientInfo.balance = stod(vWords[4]);// vWords[4] = "1760.5" for example, where balance is declared as 'double'.
//
//    return ClientInfo;
//}
//
//
//stClientInfo ConvertDataLineToRecord(const string& line, const string& delimiter = "//#//") // notice the optional parameter as it is EXPECTED for the delimiter to be //#// in the file and it happens to be the case. if the delimiter in the file has a different value, then simly keep the optional parameter as it as and in the callingt function, pass a second argument that is the value of the delimiter with the different value
//{
//    vector<string> vWords = SplitStringIntoVector(line, delimiter);  // examine the name 'vWOrds' in the mental model
//    /*                   |
//                         |---- > // added at the very end after finishing typing the "return" keywpord of the implementing function */
//
//                         // The vector variable 'vWords' is now initialized with words (or pieces of data each dataline in .txt. file is composed of, minus the //#// delimiter)
//    return CreateRecord(vWords);
//
//}
//
//
//
//vector<stClientInfo> LoadDataFromFileToVector(const string& FileName)
//{
//    vector<stClientInfo> vClientRecords;  // what's returned.
//
//    fstream file;
//
//    file.open(FileName, ios::in); // opening the 'client.txt' file in reading mode.
//
//    if (file.is_open())   // a standard procedure to ensure that the file is already open before proceeding any further //add to mental model, is the file object has the CURRENT internal state representation of "client.txt" being open.
//    {
//        string line; // ALWAYS have this step for the reading mode. // It stores each line of code that will be processed.
//        stClientInfo ClientInfo; // was added later, when it was needed.
//
//        while (getline(file, line))  // you've to pass the 1st argument as the object as it has the internal state representation of the file being open NOW.
//        {
//            ClientInfo = ConvertDataLineToRecord(line);
//
//            vClientRecords.push_back(ClientInfo);
//        }
//
//        file.close();   // IMMEDIATELY  close the file as soon as you finish reading/ writing ..from/to it.
//    }
//
//    return vClientRecords;
//}
//
//
//string ReadStringValue(const string& message)
//{
//    string value;  // waht's returned.
//
//    cout << message;
//    getline(cin >> ws, value);
//    cout << endl;
//
//    return value;
//}
//
//bool ValidateAccountNumberInRange(const string& value, size_t& MinCharacters, size_t& MaxCharacters)  // 'value' is passed by const. ref. since it will ONLY be used for comparison against the range in the while condition ( no need to pass it by value where a new memory space for it is created just for comparison)
//{
//    size_t length = value.length();
//    return (MinCharacters <= length && length <= MaxCharacters);
//}
//
//
//string ReadAccountNumberInRange(const string& message, size_t  MinCharacters, size_t MaxCharacters)  // pass by const. ref. // ranges ALWAYS passed by value.
//{
//    string value; // waht's returned.
//
//    do
//    {
//        value = ReadStringValue(message); // 'value' is to be IMMEDIATELY validated against the range, in the while condition
//
//    } while (!ValidateAccountNumberInRange(value, MinCharacters, MaxCharacters));
//
//    return value;
//}
//
//
//
//
//
//bool IsClientFoundByAccountNumber(const string& AccountNumber, stClientInfo& ClientInfo)
//// pass 'ClientInfo' by ref so it is initialized inside MAIN() so we know which record contains the account number
//// instead of looping again, inevitably (If you don't do that, then you will HAVE TO LOOP AGAIN in the printing procedure = UNOPTIMIZED code.
//{
//    vector<stClientInfo> vClientRecords = LoadDataFromFileToVector(FileName);
//
//    for (const stClientInfo& ClientRecord : vClientRecords)  // anything after the : signifies a container that's a vector in this case.
//    {
//        if (ClientRecord.AccountNumber == AccountNumber)
//        {
//            ClientInfo = ClientRecord;   // another way of returning another value.
//            return true;
//        }
//    }
//
//    return false;
//}
//
//
//void PrintAccounDetails(const stClientInfo& ClientInfo)
//{
//    cout << "\nThe following are the client details: \n";
//
//
//    cout << "\nAccount Number: " << ClientInfo.AccountNumber << endl;
//    cout << "Pin Number: " << ClientInfo.PinCode << endl;
//    cout << "Name: " << ClientInfo.Name << endl;
//    cout << "Phone Number: " << ClientInfo.PhoneNumber << endl;
//    cout << "Balance: " << to_string(ClientInfo.balance) << endl; // to display a double data type to the screen, convert it to string first.
//
//
//
//}
//
//
//int main()
//{
//  
//    size_t MinCharacters = 2;
//    size_t MaxCharacters = 12;
//
//    string AccountNumber = ReadAccountNumberInRange("Please enter AccountNumber?: ", MinCharacters, MaxCharacters);
//    /*           |
//                 |---> // added at the very end after finishing reading the "return" keyword of the implementing function. */
//
//
//    stClientInfo ClientInfo; // added when needed. 
//
//    if (IsClientFoundByAccountNumber(AccountNumber, ClientInfo))
//    {
//        PrintAccounDetails(ClientInfo);
//    }
//
//    else
//    {
//        cout << "\nClient with Account Number (" << AccountNumber << ") Not Found!" << endl;
//    }
//
//    // This function does 2 things: 
//    // 
//    // 1- Not only it returns a boolean !
//    // 2- but also, if it returns "true", then a record is also returned in which 'Account Number' is found.
//    //    This is done by initializing the structure user-defined data type variable that's declared above the function
//    //    and whose parameter is passed by reference in the implementation.
//    //    (a function can return ONE thing ONLY).
//    //
//    return 0;
//}
//
