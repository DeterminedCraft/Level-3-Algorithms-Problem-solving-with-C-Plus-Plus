
#include <iostream>
#include <string>   // to use getline()
using namespace std;

/*********************** CRUCIAL ***********************

 ConvertRecordToDataLine() is a core concept FUNCTION that must be grasped !

 Understanding this example is a PRE-REQUISITE/ CRUCIAL for FUTURE PROJECTS whether in this repo or the future ones   */


/*****************************************************************************************************************
 Here is simply the MENTAL MODEL SKELETON (Not to bore you !) & all of it's DETAILED EXPLANATIONS are below:


 // Calling in MAIN():     
 
  ConvertRecordToDataLine(ClientInfo); 

           
 // Example implementation:

   string ConvertRecordToDataLine(const stClientInfo& ClientInfo, const string& delimiter = "//#//")  // Optional parameter as '//#//' is expected delimiter value that SHOULD BE USED as to avoid future mess.
   {

    string ClientRecordLine;   // routine

    ClientRecordLine += ClientInfo.AccountNumber + delimiter;
    ClientRecordLine += ClientInfo.PinCode + delimiter;
    ClientRecordLine += ClientInfo.name + delimiter;
    ClientRecordLine += ClientInfo.PhoneNumber;
    ClientRecordLine += to_string(ClientInfo.AccountBalance); // to_string() because AccountBalance is double() // not using to_string causes a weird character to be added to the file.   

    return ClientRecordLine;
  }




*/
 //////////////////////  NOW ALL FURTHER EXPLANATIONS Plus the example is below //////////////////////////////
 

 /*
  Problem #45:  CONVERT RECORD TO DATA LINE

  Write a program to read ONE bank client data record and convert it to one data line displaying on the screen.


  *** Sample Input:

  Please Enter Client Data:

  Enter Account Number? A150
  Enter PinCode? 1234
  Enter Name? Mohammed Abu-Hadhoud
  Enter Phone? 0799399999
  Enter AccountBalance? 5000

  *** Sample Output:

  Client Record for printing is:
  A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000

 */

 /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 /*
  CRUCIAL NOTE:

  AS A RULE:
  The converted line (from a record) looks like" MemberVariableValue#//#MemberVariableValue#//#MemberVariableValue#//#MemberVariableValue#//#MemberVariableValue etc. etc. etc.

  here, we're printing out " A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000  "

  But in real-time, we save such line to file; we'll see how to do that in the next upcoming lessons.


                  Notice: The data is separated by a the separator (delimiter)  "#//#".
                          Some people will choose to separate by a comma ","
                          Where the program will work just fine.

                 HOWEVER; do NOT do that/ NEVER seperate data with a comma !
                 as having something such as A150, 1234, Mohammed Abu-Hadhoud, 0799399999, 5000.000000
                 will cause some mess.

                 Therefore, always use something (to separate the data) that can't be repeated such as
                 #//#  which IS PREFERRED

                 so when I see the provided sample output that is: A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000

                 Then, I immediately realize that this is some data with #//# added in-between
                 where it is easy to separate them again by removing the #//#

 */

 // We start the program by coding the structure user-defined data type portion:
struct stClientInfo
{
    string AccountNumber;
    string PinCode;
    string name;
    string PhoneNumber;
    double AccountBalance;
};
// so far, only a structure user-defined data type has been created and nothing more.
// the next natural step is creating a variable of this user-defined data type.
// but the main question is - Where to create this variable ?
//
// If it's going to be initialized directly, then declare it in main()
// If it's going to be initialized via user input, then declare it in a reading function of the structure user-defined data type that returns this variable.
//
// since it's the latter, start NOW implementing this function IMMEDIATELY below:


string ReadStringValue(const string& message)   // pass by constant reference.
{
    string value;  // what's returned.

    cout << message;
    getline(cin, value);  // A MUST for strings and only strings
    //cout << endl;

    return value;
}



bool ValidateStringValue(const string& text, short AcccountNumberLength)
{

    return (text.length() == AcccountNumberLength);
}



bool ValidateStringValue(const string& text, short MinNameLength, short MaxNameLength)
{

    short NameLength = text.length();

    return (MinNameLength <= NameLength && NameLength <= MaxNameLength);
}




double ReadAccountBalance(const string& message)
{
    double number;

    cout << message;
    cin >> number;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    //cout << endl;

    return number;
}



bool ValidateAccountBalance(const double& AcccountBalance, const double& MinAcccountBalanceValue, const double& MaxAcccountBalanceValue)
{
    return (MinAcccountBalanceValue <= AcccountBalance && AcccountBalance <= MaxAcccountBalanceValue);
}



bool ValidatePhoneNumberLength(const string& PhoneNumber, short PhoneNumberLength)
{
    return (PhoneNumber.length() == PhoneNumberLength);
}




bool ValidatePinCodeLength(const string& PinCode, short PinCodeLength)
{
    return (PinCode.length() == PinCodeLength);
}




////
stClientInfo ReadClientInfo(const string& MsgAcccountNumber, const string& MsgPinCode, const string& MsgName, const string& MsgPhone, const string& MsgAccountBalance,
    short MinNameLength, short MaxNameLength,
    short PhoneNumberLength, short PinCodeLength,
    short AccountNumberLength, const double& MinAccountBalanceValue, const double& MaxAccountBalanceValue)
{

    stClientInfo ClientInfo;  // what's returned.

    do
    {
        ClientInfo.AccountNumber = ReadStringValue(MsgAcccountNumber); // 'ClientInfo.AccountNumber' is to be IMMEDIATELY validated against the range, in the while condition.
        // a bit rigid for this example, as the user has to enter a 12-digit number ONLY.
    } while (!ValidateStringValue(ClientInfo.AccountNumber, AccountNumberLength));



    do
    {
        ClientInfo.PinCode = ReadStringValue(MsgPinCode);   // 'ClientInfo.PinCode ' is to be IMMEDIATELY validated against the range in the while condition.
        // in this case, the range is a specific value to matccch.
    } while (!ValidatePinCodeLength(ClientInfo.PinCode, PinCodeLength));



    do
    {
        ClientInfo.name = ReadStringValue(MsgName); // 'ClientInfo.name' is to be IMMEDIATELY validated against the range, in the while condition 

    } while (!ValidateStringValue(ClientInfo.name, MinNameLength, MaxNameLength));



    do
    {
        ClientInfo.PhoneNumber = ReadStringValue(MsgPhone);  // 'ClientInfo.Phone' is to be IMMEDIATELY validated against the range in the while condition

    } while (!ValidatePhoneNumberLength(ClientInfo.PhoneNumber, PhoneNumberLength));



    do
    {
        ClientInfo.AccountBalance = ReadAccountBalance(MsgAccountBalance);  // 'ClientInfo.AccountBalance ' is to be IMMEDIATELY validated against the range, in the while condition.

    } while (!ValidateAccountBalance(ClientInfo.AccountBalance, MinAccountBalanceValue, MaxAccountBalanceValue));



    return ClientInfo;
}

/* Or with no validation to (NOT recommended) to speed things up:


  stClientInfo ReadClientInfo
  {

  sClient Client;   // what is returned

  cout << "Enter Account Number? ";
  getline(cin, Client.AccountNumber);

  cout << "Enter PinCode? ";
  getline(cin, Client.PinCode);

  cout << "Enter Name? ";
  getline(cin, Client.Name);

  cout << "Enter Phone? ";
  getline(cin, Client.Phone);

  cout << "Enter AccountBalance? ";
  cin >> Client.AccountBalance;

   // If I'm going to use getline() at any point below from now on,
  //
  //  then after the LAST cin >> statement above,
 //   I must clear the newline character left in the input buffer by adding:
 //   cin.ignore(numeric_limits<streamsize>::max(), '\n');

 return Client;
}

*/


// we want something such as: A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000
string ConvertRecordToDataLine(const stClientInfo& ClientInfo, const string& delimiter = "//#//")
// pass by constant reference (which is CRUCIAL as structures are data heavy. In projects, a single structure variable will have hundreds if not thousands of records)
{
    string ClientRecordLine;   // routine 

    ClientRecordLine += ClientInfo.AccountNumber + delimiter;
    ClientRecordLine += ClientInfo.PinCode + delimiter;
    ClientRecordLine += ClientInfo.name + delimiter;
    ClientRecordLine += ClientInfo.PhoneNumber;
    ClientRecordLine += to_string(ClientInfo.AccountBalance); // to_string() because AccountBalance is double()    //printf("%.*f", 6, ClientInfo.AccountBalance);  // I thought I could use this.

    return ClientRecordLine;
}


stClientInfo  CreateSingleRecord()
{
    string MsgAcccountNumber = "Enter Account Number (4 digits): ";
    string MsgPinCode = "Enter PinCode (4 digits): ";
    string MsgName = "Enter Name: ";
    string MsgPhone = "Enter phone (10 digits): ";
    string MsgAccountBalance = "Enter Account Balance: ";

    short MinNameLength = 2;
    short MaxNameLength = 40;

    short PhoneNumberLength = 10;
    short PinCodeLength = 4;

    short  AccountNumberLength = 4;
    double MinAcccountBalanceValue = -1000;
    double MaxAcccountBalanceValue = 1000000000;  // a billion.



    string separator = "#//#";  // declared when it was needed.

    stClientInfo ClientInfo = ReadClientInfo(MsgAcccountNumber, MsgPinCode, MsgName, MsgPhone, MsgAccountBalance,
        MinNameLength, MaxNameLength,
        PhoneNumberLength, PinCodeLength,
        AccountNumberLength, MinAcccountBalanceValue, MaxAcccountBalanceValue);

    /*                 | ---> // added at the end after finishing the "return" keyword of the implementing function   */

       // The variable 'ClientInfo' ,of the structure user-defined data type, is now initialized with a single record.
       // 
      // Typically, in projects, this variable would have MANY RECORDS,
     // where each record contains a single user's 'many' information, such as AccountNumber,
    // PinCode, Name, PhoneNumber, and AccountBalance, which are nothing but member variables.

    return ClientInfo;
}


int main()
{
    stClientInfo ClientInfo = CreateSingleRecord();
    /*                  |
                        |--> // added at the every end, after finishing typing the "return" keyword of the implementing function.*/

                        // The structure user-defined data type variable 'ClientInfo" is now initialized with member variables ( initialized with one record).



   // we want something such as: A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000
    string RecordLine = ConvertRecordToDataLine(ClientInfo);   //IMPORTANT, the implementation has an optional parameter of "//#//" 
    // because this is the expected delimiter value for converting a record to data line.
    // 
    // UNLESS you want to have a different value for the delimiter (not recommended as //#// is what we resort to)
    //, where in this case you pass it as a 2nd argument in this calling function (do not do it !).

    cout << "\nClient Record for Printing is: ";
    cout << RecordLine << endl; // here we're printing it out. In the future, we are going to add save this line to a file.

    /*
    The block of code below is wrong,
    instead create a function that returns the desired dataline (A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000)
    as string.

    cout << "\nClient Record for Saving is : \n";
    cout << ClientInfo.AccountNumber << separator << ClientInfo.PinCode
        << separator << ClientInfo.name << separator << ClientInfo.PhoneNumber
        << separator << printf("%.*f", 6, ClientInfo.AccountBalance);  // ❌ Plus on this line, one can NOT print out a print out. */


    return 0;
}


