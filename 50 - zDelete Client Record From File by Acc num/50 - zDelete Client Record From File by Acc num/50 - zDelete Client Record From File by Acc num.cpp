
#include <iostream>
#include <fstream>
#include <vector>   // inevitable for using vectors.  
#include <string>  // to user getline() method.
using namespace std;

/*

 Problem #50:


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

 Write a program to delete client, from file, by AccountNumber:
                                   ---------

 *** Example 1:                                             ***Example 2:

 Please enter AccountNumber?: 6T1                           Please enter AccountNumber? B33

 The following are the client details:                      Client with Account Number (B33) Not Found!

 Account Number:  6T1
 Pin Code      :  6711
 Name          :  Mohammed Abu-Hadhoud
 Phone         :  521-890-4399
 Account Balance: 45000.000000

 Are you sure you want delete this client? y/n ? y

 Client Deleted Successfully.                                 // and then the program terminates.

 

*/



/* Solution:
   Regardless of what the problem is, we've a .txt file.
   So, the first instinct is to "load the data lines from the file and to the vector"
   so that the vector will contain 3 records.
   Where each record is represented by the dataline (minus the delimiter off course).

   This is done with LoadDataLinesFromFileToVector()
   but before that, a structure user-defined data type is to be created
   where the next natural step of declaring a variable of it is NEITHER done inside main() NOR inside a reading function of the structure user-defined
   data type that returns this variable (just keep on coding and such step will pop up naturally).

 */

 /*
   VRUCIAL: You mark a record for deletion and then you proceed to delete it.

 */

 // FIRST STEP EVER - code the enum part

enum enYesOrNo { Yes = 'Y', yes = 'y', No = 'N', no = 'n' }; // the enumeration constants (enumerators) that are Yes,yes,No,no are used as labels for the
// raw integeral values (in here characters are the raw integral values) they represent.
// so FOREVER forget about these raw values and ONLY use their labels from now and on.




const string FileName = "clients.txt"; // always globally as a constant string.


struct stClientInfo
{
	string AccountNumber;
	string PinCode;
	string name;
	string PhoneNumber;
	double balance;
	bool MarkForDelete = false;
};



vector<string> SplitStringToVector(string line, const string& delimiter) // pass by value since .erase() will be continuingly applied to the string.
{
	vector<string> vWords;  // wat's returned.

	short pos = 0; // goes hand in hand with the delimiter.
	string sWord;  // goes hand in hand with the delimiter.

	while ((pos = line.find(delimiter)) != string::npos)  // returns true as long as the index of the delimiter is found = delimiter is found.
	{
		// then, take a substring from 0 and including the word ONLY without the delimiter entrailing.
		sWord = line.substr(0, pos);

		if (sWord != "")   // just before processing, make sure that sWord is an ACTUAL WORD
		{
			// and now process sWord:
			vWords.push_back(sWord);

			// then immediately erase from 0, the word PLUS the delimiter that comes after it.
			line.erase(0, pos + delimiter.length());
		}
	}

	if (line != "")   // as long as 'line' contains a FINAL ACTUAL WORD, then process it immediately
	{
		vWords.push_back(line);
	}

	return vWords;
}



stClientInfo CreateRecordClientInfo(const vector<string>& vWords)
{
	stClientInfo ClientInfo;  // the next natural step of finally declaring a variable of the structure user-defined data type.

	ClientInfo.AccountNumber = vWords[0];
	ClientInfo.PinCode = vWords[1];
	ClientInfo.name = vWords[2];
	ClientInfo.PhoneNumber = vWords[3];
	ClientInfo.balance = stod(vWords[4]);

	return ClientInfo;
}




stClientInfo ConvertDataLineToRecord(const string& line)   // pass by constant reference.
{
	string delimiter = "//#//";

	vector<string> vWords = SplitStringToVector(line, delimiter);

	return CreateRecordClientInfo(vWords);
}



vector<stClientInfo> LoadDataLinesFromFileToVector(const string& FileName)
{
	vector<stClientInfo> vRecordsClientInfo;  // what's returned.

	fstream file;

	file.open(FileName, ios::in);  // open trhe file in read-mode ONLY.

	if (file.is_open())
	{
		string line;

		stClientInfo ClientInfoRecord;  // declared later as soon as it was needed.

		while (getline(file, line))
		{
			ClientInfoRecord = ConvertDataLineToRecord(line);

			vRecordsClientInfo.push_back(ClientInfoRecord);
		}

		file.close();  // as soon as you're reading (or writing) close the file !
	}

	return vRecordsClientInfo;
}



string ReadStringValue(const string& message)
{
	string value;  // what's returned.

	cout << message;
	getline(cin >> ws, value); // the portion "cin >> ws"  is to cvlear any data left in buffer (a much easier alternative to using cin.ignore())
	cout << endl;

	return value;
}



bool ValidateAccountNumberInRange(const string& value, size_t MinStringLength, size_t MaxStringLength)  // pass 'value' by constant reference since it is going to ONLY be used for comparison against the range (no need to create a new memory space for it just for the pusrpoise of comparing it)
{
	size_t length = value.length();

	return (MinStringLength <= length && length <= MaxStringLength);
}




string ReadAccountNumber(const string& message, short MinStringLength, short MaxStringLength) // pass by cosnt. ref. // ranges ALWAYS passed by value.
{
	string value;   // what's returned.

	do
	{
		value = ReadStringValue(message);  // 'value'entered by user is to be IMMEDIATELY validated against the range, in the while condition.


	} while (!ValidateAccountNumberInRange(value, MinStringLength, MaxStringLength));

	return value;

	// The above block of code is to be sequentially composed line by line
	// and at the end, implement the functions for ReadStringValue() & ValidateAccountNumberInRange()
}


bool IsAccountNumberFound(const string& WantedAccountNumber, const vector<stClientInfo>& vRecordsClientInfo, stClientInfo& FoundRecordClientInfo) // crucial to pass "ClientInfoFoundRecord" by reference.
{
	for (stClientInfo ClientInfo : vRecordsClientInfo)  // to the right of : will be recognized as a container by the compiler (so it has to be).
	{
		if (ClientInfo.AccountNumber == WantedAccountNumber)
		{
			FoundRecordClientInfo = ClientInfo;  // the 1st value returned ( tells us which record has the wanted account number).
			return true;  // the 2nd value returned.
		}
	}
}




void PrintClientDetails(const stClientInfo& FoundRecordClientInfo)   // pass by constant reference.
{
	cout << "The following are the client details: \n\n";

	cout << "Account Number: " << FoundRecordClientInfo.AccountNumber << endl;
	cout << "Pin Code: " << FoundRecordClientInfo.PinCode << endl;
	cout << "Name: " << FoundRecordClientInfo.PinCode << endl;
	cout << "Phone Number: " << FoundRecordClientInfo.PhoneNumber << endl;
	cout << "Account Balance: " << FoundRecordClientInfo.balance << endl;

}



char ReadCharacterValue(const string& message)   // pass by cosntant reference
{
	char character; // what's returned

	cout << message;
	cin >> character;  // remember that .getline() is ONLY used for strings.
	cout << endl;

	return character;
}



bool ValidateUserResponse(const char& character)  // pass by constant reference
{
	return (character == 'Y' || character == 'y' || character == 'N' || character == 'n');
}


char ReadUserResponse_yn(const string& message)
{
	char character; // what's returned

	do
	{
		character = ReadCharacterValue(message);  // 'character' is to be IMEMDIATELY validated against the range, in the while condition.

	} while (!ValidateUserResponse(character));


	return character;

	// the above lines of code are to be sequentially composed line by line
	// and at the end, implement all the functions one by one.
}


enYesOrNo CastToEnumFromCharacter(const char& response)
{
	return (enYesOrNo)response;
}


void MarkRecordForDeletion(stClientInfo FoundRecordClientInfo) // by value to change the value of the flag member.
{
	FoundRecordClientInfo.MarkForDelete = true;
}

string ConvertRecordToDataLine(const vector<stClientInfo>& vRecordsClientInfo)
{

}

void WriteDataToFile(const string& FileName, const vector<stClientInfo>& vRecordsClientInfo)
{
	fstream file;

	file.open(FileName, ios::out);  // open file in write-mode only clearing everything as soon as file is opne !

	if (file.is_open())
	{
		file << ConvertRecordToDataLine(vRecordsClientInfo);

		file.close();  // as soon as you're reading (or writing) close the file !
	}
}

void CompareEnumResponseWithEnumerators(const enYesOrNo& EnumResponse, const stClientInfo& FoundRecordClientInfo, const vector<stClientInfo>& vRecordsClientInfo)
{
	switch (EnumResponse)
	{

	case enYesOrNo::Yes:

		MarkRecordForDeletion(FoundRecordClientInfo);
		WriteDataToFile(FileName, vRecordsClientInfo);
	}
}

void DeleteDataLineFromFileByValue(const string& FileName, vector<stClientInfo> vRecordsClientInfo)
{
	size_t MinStringLength = 2;
	size_t MaxStringLength = 15;
	string WantedAccountNumber = ReadAccountNumber("Please enter AccountNumber ?: ", MinStringLength, MaxStringLength);

	stClientInfo FoundRecordClientInfo;

	if (IsAccountNumberFound(WantedAccountNumber, vRecordsClientInfo, FoundRecordClientInfo))  // in addition to the boolean value returned, the record in which the value is found must be returned as well.
	{
		// 'FoundRecoredClientInfo' has been initialized.
		PrintClientDetails(FoundRecordClientInfo);

		char response = ReadUserResponse_yn("Are you sure you want delete this client? y/n: ");
		enYesOrNo EnumResponse = CastToEnumFromCharacter(response);

		CompareEnumResponseWithEnumerators(EnumResponse, FoundRecoredClientInfo, vRecordsClientInfo);


	}

	else
	{
		cout << "Client with Account Number(" << WantedAccountNumber << ") Not Found!";
	}



}



int main()
{
	vector<stClientInfo> vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);

	// the variable 'vRecordsClientInfo' is now initialized with records 

	// so far everything was the routine of  قبل حتى طأطأ و السلام عليكم // as we knew that we have a .txt. file.
	// Now, we deal with the problem itself:



	DeleteDataLineFromFileByValue(FileName, vRecordsClientInfo);


	return 0;
}














///* Solution:
//   When you notice this .txt file, the first instinct is to 
//   "load these datalines from the file and into a vector" where each dataline represents a record inside the vector (minus the delimiter off course)
//    and we go from there as this is the MOST BASIC INEVITABLE STEP.
//
//    Now, you start coding the structure portion of the code as each dataline is a series of member variables separated by the delimiter "//#//"
//
//    Also, notice that, the values of the member variables are already included in the .txt file.
//    This means that there is no need to declare a variable of the struccture user-defined data type 
//    whether inside the MAIN() or inside a reading proccedure of the structure user-defined data type that returns this variable.
//    == neither this. nor that. So just start coding normally and encountering this step will be natural and easy.
//
//
//*/
//
//const string FileName = "Clients.txt";   // declare the file name globally.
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
//
//vector<string> SplitStringToVector(string line, const string& delimiter) /// 'line' is passed by value as we will continually apply the .erase() on it.
//{
//    vector<string> vWords;  // make sure that you always use the naming 'vWords' in this split function (based on a delimiter) that returns a vector of words.
//
//    short pos = 0;  // goes hand in hand with the delimiter.
//    string sWord;
//
//    while ((pos = line.find(delimiter)) != string::npos)   // evaluates to 'true' when the index of the delimiter is found = when delimiter is found.
//    {
//        // then take a substring from 0 and inccluding the word WITHOUT the delimiter than ccomes after it.
//        sWord = line.substr(0, pos); 
//
//        if (sWord != "") // just before processing, ensure that the word is an ACTUAL WORD.
//        {
//            vWords.push_back(sWord);
//        }
//        // IMMEDIATELY after proccessing, delete from index 0 up to inccluding the word and the delimiter that comes after it.
//        line.erase(0, pos + delimiter.length());  // .erase() is a modifying member that DIRECCCTLY influence 'line' (not a returning funcction).
//    }
//    // Now, there ccomes a point where we keep on erasing () from the string so that it only contains one word
//    // whiccch is normally not entrailed by a delimiter.
//    // this means that the while statement will evalauate to false whiccch means that the final word is not stored in 'sWord'
//    // so that it could be processed.
//    // to overccome this issue:
//    if (line != "")  // as long as 'line' ccontains an ACTUAL WORD, then process it direcctly.
//    {
//        vWords.push_back(line);
//    }
//
//    return vWords;
//}
//
//
//stClientInfo CreateRecord(const vector<string>& vWords)
//{
//    stClientInfo ClientInfo;   // what's returned.  // the next natural step of ccreating a variable of the structure user-defined data type.
//
//    ClientInfo.AccountNumber = vWords[0];
//    ClientInfo.PinCode = vWords[1];
//    ClientInfo.Name = vWords[2];
//    ClientInfo.PhoneNumber = vWords[3];
//    ClientInfo.balance = stod(vWords[4]); // since the member variable 'balance' is deccclared as double, then ensure that a double is stored inside it. so we cconvert the balance that is stored as a string word to double.
//    // otherwise, a weird value will be stored into balance that is the result of the compiler's implicccit cconversion from string to double.
//
//    return ClientInfo;
//}
//
//
//stClientInfo ConvertDataLineToRecord(const string& line)
//{
//    string delimiter = "//#//";       // checck the mental model.
//
//    vector<string> vWords = SplitStringToVector(line, delimiter);  // it is ESSENTIAL TO USE the naming vWords in the mental model.
///*                   |
//                     |---> // aded at the very end, after finishing typing the "return" keyword of the implementing function. */
//
//    return CreateRecord(vWords);     // ensure that the mental model uses the naming CreateRecord()
//}
//
//
//vector<stClientInfo> LoadDataFromFileToVector(const string& FileName) // pass by constant reference.
//{
//    vector<stClientInfo> vClientRecords;   // what's returned.
//
//    fstream file;
//
//    file.open(FileName, ios::in);  // open the Clients.txt in reading mode only.
//
//    if (file.is_open())   // a ccommon procedure to ensure that the file is open before moving forward.
//    {
//        string line;  // the inevitable step when it ccomes to reading as it will be used to store eacch dataline before processing it further.
//
//        stClientInfo ClientInfo;  // declared later when it was needed.
//
//        while (getline(file, line)) // the object must be passed as the 1st argument as it CCURRENTLY has the internal state of the file being open.
//        {
//            // so line will store, for example, "145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000 "
//            ClientInfo = ConvertDataLineToRecord(line);
//
//            vClientRecords.push_back(ClientInfo);
//        }
//
//        file.close(); // IMMEDIATELY close the file after reading or writing ALWAYS.
//    }
//
//    return vClientRecords;
//
//}
//
//
//stClientInfo FindRecordWithTheAccountNumber(const vector<stClientInfo>& vClientRecords, const string& AccountNumber)
//{
//    for (const stClientInfo& ClientRecord : vClientRecords)
//    {
//        if (ClientRecord.AccountNumber == AccountNumber)
//        {
//            return ClientRecord;
//        }
//    }
//}
//
//
//
//
//
//vector<stClientInfo> DeleteClientFromVector(const stClientInfo &ClientInfo, vector<stClientInfo> vClientRecords)  // pass the vector by value as you are going to delete from it UNLESS you want to change the original vector whicch is not reccommended unless you are asked to do so.
//{
//    //vector<stClientInfo> vClientRecords; // it is already defined in the parameter.
//
//    for (stClientInfo& ClientRecord : vClientRecords)  // pass by reference so that we mutate (delete) the vector we will return (declared in the param)
//    {                                                  // if you pass by value, then only the local ccopy will be cchanged and no ccchange would happen.
//        if (ClientRecord == ClientInfo)
//        {
//            ClientRecord = " ";
//        }
//    }
//
//    return vClientRecords;
//}
//
//
//void FindAndDeleteClientByAccountNumber(const string& AcccountNumber)
//{
//    bool DeleteMore;
//    stClientInfo ClientInfo;  // added when it was needed.
//
//    vector<stClientInfo> vClientRecords = LoadDataFromFileToVector(FileName);
//   /*                       |
//                            |--> // added at the end, after finishing typing the return keyword of the implementing function. */
//    
//    // the vector variable 'vClientRecords' is now initialized with records ( a record is a structure user-defined variable that has member variables inside it).
//    do
//    {
//
//        ClientInfo = FindRecordWithTheAccountNumber(vClientRecords, AcccountNumber);
//        
//        DeleteClientFromVector(ClientInfo, vClientRecords);
//
//
//
//        // later implement the lines of code for deleting.
//
//    } while (DeleteMore);
//}
//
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
//int main()
//{
//    size_t MinCharacters = 2;
//    size_t MaxCharacters = 12;
//
//    FindAndDeleteClientByAccountNumber(ReadAccountNumberInRange("Please enter AccountNumber?: ", MinCharacters, MaxCharacters));
//
//
//
//    return 0;
//}


