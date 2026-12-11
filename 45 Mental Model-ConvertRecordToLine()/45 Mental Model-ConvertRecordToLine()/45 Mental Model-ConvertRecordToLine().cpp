
#include <iostream>
#include <string>   // to use getline()
using namespace std;

/*********************** CRUCIAL ***********************

 It's CRUCIAL to understand this example VERY WELL + The REST of the examples that follow it

 As FUTURE PROJECTS (in this repo and future repo) will build on these examples.   */


 /*
  Problem #45:  CONVERT RECORD TO LINE

  Write a program to read bank client data record and convert it to one line.

  Sample Input:

  Please Enter Client Data:

  Enter Account Number? A150
  Enter PinCode? 1234
  Enter Name? Mohammed Abu-Hadhoud
  Enter Phone? 0799399999
  Enter AccountBalance? 5000

  Sample Output:

  Client Record for Saving is:
  A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000       

 */
 /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 /*
  CRUCIAL NOTE:
  here, we're printing out " A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000  "
  In real-time. we save such line to file.
  In the future, we will see how to save it to a file WHICH IS WHAT IS DOE IN PROJECTS.




  ( SIMPLY converting this data to one line)
                  Notice: The data is separated by a separator "#//#".
                          Some people will choose to separate by a comma ","
                          Where the program will work just fine.

                 HOWEVER; NEVER seperate data with a comma !
                 as having something such as A150, 1234, Mohammed Abu-Hadhoud, 0799399999, 5000.000000
                 will cause some mess.
                 Therefore, always use something (to separate the data) that can't be repeated such as
                 #//#  which IS PREFERRED

                 so when I see the provided sample output as shown below,
                 I immediately realize that this is some data with #//# added in-between
                 where it is easy to separate them again by removing the #//#

 */


struct stClientInfo
{
    string AccountNumber;
    string PinCode;
    string name;
    string PhoneNumber;
    double AccountBalance;
};
// so far, only a structure user-defined data type has been created and nothing more.
// the next natural step is cccreating a variable of this user-defined data type.
// but the main question is - Where to create this variable ?
//
// If it's going to be initialized directly, then declare it in main()
// If it's going to be initialized via user input, then declare it in a reading function that returns this variable.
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
        ClientInfo.AccountBalance = ReadAccountBalance(MsgAccountBalance);  // 'ClientInfo.AccountBalance ' is to be IMMEDIATELY validated against the range, in the while condition.

    } while (!ValidateAccountBalance(ClientInfo.AccountBalance, MinAccountBalanceValue, MaxAccountBalanceValue));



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
        ClientInfo.PinCode = ReadStringValue(MsgPinCode);   // 'ClientInfo.PinCode ' is to be IMMEDIATELY validated against the range in the while condition.
        // in this case, the range is a specific value to matccch.
    } while (!ValidatePinCodeLength(ClientInfo.PinCode, PinCodeLength));


    return ClientInfo;
}

/* Or with no validation (NOT recommended):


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
string ConvertRecordToLine(const stClientInfo& ClientInfo, const string &separator)
  // pass by constant reference (which is CRUCILA as structures are data heavy. In projects, a single structure variable will have hundreds if not thousands of records)
{
    string ClientRecordLine;   // routine 
   
    ClientRecordLine += ClientInfo.AccountNumber + separator;
    ClientRecordLine += ClientInfo.PinCode + separator;
    ClientRecordLine += ClientInfo.name + separator;
    ClientRecordLine + to_string(ClientInfo.AccountBalance); // to_string() because AccountBalance is double()    //printf("%.*f", 6, ClientInfo.AccountBalance);  // I thought I could use this.

    return ClientRecordLine;
}


int main()
{
    string MsgAcccountNumber = "Enter Account Number: ";
    string MsgPinCode = "Enter PinCode: ";
    string MsgName = "Enter Name: ";
    string MsgPhone = "Enter phone: ";
    string MsgAccountBalance = "Enter Account Balance: ";

    short MinNameLength = 2;
    short MaxNameLength = 40;

    short PhoneNumberLength = 10;
    short PinCodeLength = 4;

    short  AccountNumberLength = 12;
    double MinAcccountBalanceValue = -1000;
    double MaxAcccountBalanceValue = 100000;  // a billion.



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




       // we want something such as: A150#//#1234#//#Mohammed Abu-Hadhoud#//#0799399999#//#5000.000000
    string RecordLine = ConvertRecordToLine(ClientInfo, separator);   //takes 2 arguments //this is the UTILITY FUNCTION to be used in projects 
    cout << "\nClient Record for Saving is :";
    cout << RecordLine << endl; // here we're printing it out. In the future, we are going to add save this line to a file.
    /*
    // the block of code below is wrong, instead create a function that returns the desired output as string:

    cout << "\nClient Record for Saving is : \n";
    cout << ClientInfo.AccountNumber << separator << ClientInfo.PinCode
        << separator << ClientInfo.name << separator << ClientInfo.PhoneNumber
        << separator << printf("%.*f", 6, ClientInfo.AccountBalance);  // Plus on this line, one can NOT print out a print out. */


    return 0;
}


