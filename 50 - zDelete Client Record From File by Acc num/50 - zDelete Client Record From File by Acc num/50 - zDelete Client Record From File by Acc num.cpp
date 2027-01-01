

#include <iostream>
#include <vector>  // inevitable for using vectors.
#include <fstream> 
#include <string>  // for using getline()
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

 Write a program to delete client by AccountNumber:


 *** Example 1:                                             ***Example 2:

 Please enter AccountNumber?: 6T1                           Please enter AccountNumber? B33

 The following are the client details:                      Client with Account Number (B33) Not Found!

 Account Number:  6T1
 Pin Code      :  6711
 Name          :  Mohammed Abu-Hadhoud
 Phone         :  521-890-4399
 Account Balance: 45000.000000

 Are you sure you want delete this client? y/n ? y

 Client Record Successfully Deleted From File.

 // and then the program terminates.

*/




// Solution:
// Delete Client = Delete Client Record DataLine FROM FILE
const string FileName = "clients.txt";

// we start by coding the enum part, then the structure one

enum enYesOrNo { Yes = 'Y', yes = 'y', No = 'N', no = 'n' };
// the enumeration constants (enumerators) that are Yes, yes, No, no act as labels for the raw integral
// values they represent (the raw integral values here are characters).
// so FOREVER FORGET about these raw values and only use their label.
// so far only an enum user-defined data type has been created and nothing more.

struct stClientInfo
{
	string AccountNumber;
	string PinCode;
	string name;
	string PhoneNumber;
	double AccountBalance;
	bool MarkForDelete = false; // we add this right awayone as deleting record(s) is involved.
};
// so far, only a structure user-defined data type has been created and nothing more.
// the next natural step is creating a variable of this structure user-defined data type
// 
// But the main questions is, where to declare this variable ?
//
// - if it's going to be initialized directly, then declare it in main()
// - if it's going to be initialiozed via reading user-inoput, then declare it inside a reading function
//   of the structure user-defined data type that returns this variable.
//
// It's non of these 2 options
// as the member variables are already initialized in the file. 
// so continue to code normally and this step will be encountered naturally.


vector<string> SplitStringIntoVector(string line, const string& delimiter = "//#//") //  line is to be passed by value as .erase() will be repeatedly used on the string since we'll be splittting baed on the delimiter
{ // here optional parameters of //#// is passed as it's expected when it comes to record datalines. If the .txt file contains a different delimiter
	// then you could call that different value in the call of this implementation.
	vector<string> vWords;  // what's returned.

	short pos = 0;  // goes hand in hand with the delimiter.
	string sWord; // goes hand in hand with the delimiter.

	while ((pos = line.find(delimiter)) != string::npos)  // if the index of the delimiter is found, then true is returned. 
		//If index not found then .find() returns a huge value; storing it inside the reserved variable 'npos' so that false is returned.
	{
		// delimiter is found, so take a substring from 0 and including the word WITHOUT THE DELIMITER entrailing it
		sWord = line.substr(0, pos);

		// now before processing sWord, ensure that it has an ACTUAL value
		if (sWord != "")
		{
			vWords.push_back(sWord);  // the processing
			// now as soon as you're finished processing the word. Erase from index 0 including the processed word PLUS the delimiter entrailing it
		}
		line.erase(0, pos + delimiter.length());   // .erase() is NOT a function that returns anything; it's a modifying member that directly works on the string/
	}
	// now, we'll reach a point where we keep on erasing over and over till the string contain the last word
	// which is not normally entrailed by the delimiter. In this case, the while() returns false
	// to overcome this issue:

	if (line != "")  // as long as the string contains an ACTUAL last word then process it asap.
	{
		vWords.push_back(line);
	}

	return  vWords;
}



stClientInfo CreateRecordClientInfo(const vector<string>& vWords)  //   remember"  145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000
{
	stClientInfo ClientInfo;   // finally, the next natural step of declaring a variable of the structure user-defined data type.

	ClientInfo.AccountNumber = vWords[0];
	ClientInfo.PinCode = vWords[1];
	ClientInfo.name = vWords[2];
	ClientInfo.PhoneNumber = vWords[3];
	ClientInfo.AccountBalance = stod(vWords[4]);   // convert from string to double, otherwise 'AccountBalance' will store some unexpected character.

	return ClientInfo;

}


stClientInfo ConvertDataLineToRecord(const string& line)
{
	vector<string> vWords = SplitStringIntoVector(line);

	return CreateRecordClientInfo(vWords);
}




vector<stClientInfo> LoadDataLinesFromFileToVector(const string& FileName) // pass by constant reference
{
	vector<stClientInfo> vRecordsClientInfo;   // what's returned.

	fstream file;

	file.open(FileName, ios::in);  // open "clients.txt" in reading mode

	if (file.is_open())  // a procedure to ensure that the file has been opened so we can proceed
	{
		string line;  // a FIXED mandatory step for the reading-mode

		stClientInfo ClientInfo; // declared when needed.

		while (getline(file, line))  // 1st argument is the object telling the getline() that "clients.txt" is open
		{
			ClientInfo = ConvertDataLineToRecord(line);    // reminder: line argument =  145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000   for example.

			vRecordsClientInfo.push_back(ClientInfo);
		}
		file.close(); // immediately close the file when done reading (or even writing)
	}
	else
	{
		cout << "@@@@@ File can NOT be opened\n";
	}

	return vRecordsClientInfo;

}


string ReadStringValue(const string& message)
{
	string value; //what's returned.

	cout << message;
	getline(cin >> ws, value);   // the portion "cin >> ws" is more optimizing for doing the cin.ignore() stuff.
	cout << endl;

	return value;
}



bool ValidateAccountNumberLength(const string& value, size_t MinCharacters, size_t MaxCharacters)  // pass by constant reference as it will ONLY be used for comparison against the range (no need to create a new memory space just for it).
{
	size_t Stringlength = value.length();   // remember that .length() returns value of the size_t  data type.

	return (MinCharacters <= Stringlength && Stringlength <= MaxCharacters);
}


string ReadAccountNumber(const string& message, size_t MinCharacters, size_t MaxCharacters) // pass by cosntasnt refeence  // ranges ALWAYS passed by value unless they are designate large space in memory such as int, double, and what have you.
{
	string value;  // what's returned.

	do
	{
		value = ReadStringValue(message);  // 'value' is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidateAccountNumberLength(value, MinCharacters, MaxCharacters));


	return value;

	// the above lines of code are to be sequentially composed line by line, and at the end implement all the functions above
}


bool IsAccountNumberFound(const string& AccountNumber, const vector<stClientInfo>& vRecordsClientInfo, stClientInfo& FoundRecord)   // pass by ref. only so it could be initialized.
{
	for (const stClientInfo& RecordClientInfo : vRecordsClientInfo)
	{
		if (RecordClientInfo.AccountNumber == AccountNumber)
		{
			FoundRecord = RecordClientInfo;  // equivalent to the first return 
			return true;
		}

	}

	return false;
}




void PrintClientRecordInfo(const stClientInfo& FoundRecord)
{
	cout << "The following are the client details: \n\n";

	cout << "Account Number: " << FoundRecord.AccountNumber << endl;
	cout << "Pin Code: " << FoundRecord.PinCode << endl;
	cout << "Name: " << FoundRecord.name << endl;
	cout << "Phone Number: " << FoundRecord.PhoneNumber << endl;
	cout << "Account Balance: " << FoundRecord.AccountBalance << endl;
}


char ReadCharacterValue(const string& message)
{
	char character;  // what's returned.

	cout << message;
	cin >> character;   // getline() is ONLY for strings.
	cout << endl;

	return character;
}


bool ValidateResponseDeleteorNot(const char& character) // pass by constant reference.
{
	return (character == 'y' || character == 'Y' || character == 'n' || character == 'N');
}



char ReadResponseDeleteOrNot(const string& message)
{
	char character; // what's returned.

	do
	{
		character = ReadCharacterValue(message); // 'character' is to be IMMEDIATELTY validated against the range, in the while condition.

	} while (!ValidateResponseDeleteorNot(character));

	return character;

	// the above lines of code are to be sequentialy composed line by line
	// and at the end, implement the functions above.
}



enYesOrNo CastToEnumFromChar(const char& YesNoResponse)
{
	return (enYesOrNo)YesNoResponse;
}


void MarkRecordForDeletion(const stClientInfo& FoundRecord, vector<stClientInfo>& vRecordsClientInfo) // the vector must be passed by reference.
{
	for (stClientInfo& RecordClientInfo : vRecordsClientInfo)
	{
		if (RecordClientInfo.AccountNumber == FoundRecord.AccountNumber)
		{
			RecordClientInfo.MarkForDelete = true;
		}
	}

}

string ConvertRecordToDataLine(const stClientInfo& RecordClientInfo, const string& delimiter = "//#//")
{
	string DataLine;

	DataLine += RecordClientInfo.AccountNumber + delimiter;
	DataLine += RecordClientInfo.PinCode + delimiter;
	DataLine += RecordClientInfo.name + delimiter;
	DataLine += RecordClientInfo.PhoneNumber + delimiter;
	DataLine += to_string(RecordClientInfo.AccountBalance);

	return DataLine;
}


void SaveVectorElementsToFile(vector<stClientInfo> vRecordsClientInfo, const string FileName)
{
	fstream file;

	file.open(FileName, ios::out);   // in write-mode.

	if (file.is_open())
	{
		for (const stClientInfo& RecordClientInfo : vRecordsClientInfo)
		{
			if (RecordClientInfo.MarkForDelete == false)
			{
				file << ConvertRecordToDataLine(RecordClientInfo) << endl;
			}
		}

		file.close();   // IMMEDIATELY close the file after you finish writing (or reading) to it.
	}



}

void ProcessEnumYesNoResponse(const enYesOrNo& EnumYesNoResponse, const stClientInfo& FoundRecord, vector<stClientInfo>& vRecordsClientInfo)   // pass by constant reference.
{
	switch (EnumYesNoResponse)
	{
	case enYesOrNo::Yes:
	case enYesOrNo::yes:

		MarkRecordForDeletion(FoundRecord, vRecordsClientInfo);
		SaveVectorElementsToFile(vRecordsClientInfo, FileName);
		// above line: all client records will be saved (after converting them to datalines) except for the one that's marked for deletion by having its member variable MarkForDelete set to true.

		//  Refresh the vector to reflect the updated file: NOT REQUIRED here but will do it ANYWAY:
		vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);  // correct ! as vRecordsClientInfo is passed by reference.
		// so that, 'vRecordsClientInfo' is updated (re-initialized) inside MAIN()


		cout << "Client record successfuly deleted from file!\n";
		break; // essential


	case enYesOrNo::No:
	case enYesOrNo::no:

		break; // essential   // If not included, then when the user enters N or n, then the Default statement message appears before terminating 

		// no feedback for responding with n/N; the program simpy terminates per requirement/ 


	default:
		cout << "Error - Unexpected value in var 'EnumYesNoResponse' ";


	}
}



void DeleteClientRecordDataLineFromFileByUniqueIdentifier(const string& AccountNumber, vector<stClientInfo>& vRecordsClientInfo)  // make sure you pass the vector by ref.as inside this procedure, one'd call MarkRecordForDeletion() that sets the value of the flag member variable.
{
	stClientInfo FoundRecord;   // added when needed. pass it as argument and in the implementation pass by ref. so it can be initialized.

	if (IsAccountNumberFound(AccountNumber, vRecordsClientInfo, FoundRecord))   // you need to return 2 things: 1- true/false  2- if true, ALSO return the record in which the account number is found.
	{
		// 'FoundRecord' is now initialized.
		PrintClientRecordInfo(FoundRecord);

		char YesNoResponse = ReadResponseDeleteOrNot("\nAre you sure you want delete this client  y / n ? : ");

		enYesOrNo EnumYesNoResponse = CastToEnumFromChar(YesNoResponse);
		ProcessEnumYesNoResponse(EnumYesNoResponse, FoundRecord, vRecordsClientInfo);
		// For the above line: comparing 'EnumYesNoResponse' in a switch statement against the enumeration constants (enumerators) we coded above.
		// Instead of naming it: CompareEnumValueAgainstEnumerators(), will use ProcessEnumYesNoResponse


	}

	else
	{
		cout << " Client with Account Number (" << AccountNumber << ") Not Found!\n";
	}
}






int main()
{
	// after coding the enum and the structure portions,
	// since you have a .txt file, then immediatetly   قبل طأطأ و السلام عليكم
	// we load data line from the file and into the vector.

	vector<stClientInfo> vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);
	/*                                  |
										|--->  // added at the very end, after finishing typing the "return" keyword of the implementing function.*/
    
	/*
	//for debugging: 
	cout << "-------------------For Debugging Purposes-------------------\n";
	cout << vRecordsClientInfo.size() << endl;
	cout << "---------------------------\n";
	*/
	

	size_t MinCharacters = 2;
	size_t MaxCharacters = 15;

	string AccountNumber = ReadAccountNumber("Please enter AccountNumber ?: ", MinCharacters, MaxCharacters);
	/*             |
				   |---->    // added at the very end, after finishing typing the "return" keyword of the implementing function. */


	DeleteClientRecordDataLineFromFileByUniqueIdentifier(AccountNumber, vRecordsClientInfo);

	/*  // commented out (debugging / verification lines of code:)
	
	cout << "\n***********Ensuring that the vector now has the updated loaded datalines from the file.******************";
	for (const stClientInfo& RecordClientInfo : vRecordsClientInfo)
	{
		cout << " \nAccountNumber: " << RecordClientInfo.AccountNumber << endl;
		cout << " PinCode: " << RecordClientInfo.PinCode << endl;
		cout << " name: " << RecordClientInfo.name << endl;
		cout << " PhoneNumber: " << RecordClientInfo.PhoneNumber << endl;
		cout << " AccountBalance: " << RecordClientInfo.AccountBalance << endl;
		cout << "---------------------------------------------------\n";
	} */


	return 0;
}


/*
	   // Below- instead of a switch statement (not preferrable even though it's the instructor's solution):
	   if (EnumYesNoResponse == enYesOrNo::Yes || EnumYesNoResponse == enYesOrNo::yes)
	   {
		   MarkRecordForDeletion(FoundRecord, vRecordsClientInfo);  // mark record for deletion by setting its flag member variable to true.

		   SaveVectorElementsToFile(vRecordsClientInfo);
	   }
*/

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////















