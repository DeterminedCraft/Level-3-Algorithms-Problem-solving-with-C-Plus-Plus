
#include <iostream>
#include <string>   // for using the getline() method. Indispensable.
#include <fstream>  // to gain access to all methods present in the file stream library.
using namespace std;



// Tip la nafsi:
// 
// 1- The getline() new addition:

  /* we have learnt that mixing cin and getline CAUSES ISSUES
  *
	 so the pre-caution  is that if you have a cin   and then if a   getline()  would be used after it
	 then, you have to include the cin.ignore() line after the cin
	 so that a string input containing a space (ex:  Ahmad El-Aina) is saved entirely instead of only "Ahmad"

	 and the root cause of the probem as documented previously is that
	 with cin,
	 if you enter a string such as "Hi" and then click on ENTER
	 the, in the buffer, there  would exists Hi\n
	 where the variable will store "Hi" and \n is left in the buffer.

	 In this case, the next getline() will see \n in the buffer,
	 as a result it will "think" that a space has been entered so that a space is saved in the variable
	 and this is why you see that you can not enter a value and the program reveals to the user the next input message.


	 2- Again, just pay attention to the structure where inside main(),
		you will have AddUsers()  and nothing more

		and inside AddRecords() inplementation, you will have the entire main code that contains the do ..while() loop
		which contains AddNewRecord() that ALSO converts the record to data line and save it into the file



		3- Another note: Have a version that utilizes enums and another one that does not
						 where we take advantage of the ToUpper/ToLower string functions
						 that we have learnt earlier.




  */
  /*
   Problem #47

   Write a program to ask you to enter clients and save them to a file.

   Sample Run:-

   Adding New Client:

   Enter Account Number? A150
   Enter PinCode? 1234
   Enter Name? Mohammed Abu-Hadhoud
   Enter Phone? 09389838
   Enter AccountBalance? 9000

   Client Added Successfully, do you want to add more clients ( Y/y or N/n)?

  */


  /* Explanation:

	 So this is a program that asks you to enter users' records
	 where each record is stored into a variable of the structure user-defined data type.

	 When the program asks you whether you want to add a new user or not:

	 After the reponse is typed (Y/y or N/n) and the ENTER button is clicked,
	 then this single record is converted into a data line using ConvertRecordToLine()
		  and THEN IMMEDIATELY STORED INTO A FILE.

	 Note: For better presentation & formatting,
		   Responding with Yes should clear the screen so that a new record is to be added.
  */





  // You start the program by coding the enum part (When it's possible & logical to do so):
enum enYesOrNo { Yes = 'Y', yes = 'y', No = 'N', no = 'n' };
// the enumeration constants (enumerators) that are Yes, yes, No, no are nothing but labels 
// for the raw integral values they represent (either integers or characters- Here they are characters).

// so far, ONLY an enum user-defined data type has been created and nothing else.

// then, ask yourself - can we code the structre user-defined data type part ? (do so ONLY if it's logical and possible to do so):
struct stClientInfo
{
	string AccountNumber;
	string PinCode;
	string name;
	string PhoneNumber;
	double AccountBalance;
};
// so far, only a structure user-defined data type has been created and nothing more.
// The next natural step is creating a variable of this structure user-defined data type.
//
// But the main question is - Where to declare this variable ?
//
// - If it's going to be initialized directly, then declare it inside MAIN()
// - If it's going to be initialized via reading user input, then declare it inside a READING FUNCTION of the sructure user-defined
//   data type that returns this variable.
//
// Since it is the latter, then NOW start implementing this function IMMEDIATELY BELOW:
//

string ReadStringValue(const string& message)
{
	string value;  // what's returned.

	cout << message;
	getline(cin >> ws, value);   // * Introducing the cin >> ws inside .getline() in order to overcome the work of adding cin.ignore() right after the cin line...in the case that .getline() is to be executed after cin (do more reseach on this new concept inplemented here)
	cout << endl;

	return value;
}




bool ValidateStringInRange(const string& value, size_t MinLength, size_t MaxLength)  // pass by const. ref. as 'value' is ONLY used for comparison against the range (no need to create a new memory space for it just to do the comparison).
{                                                                                          // ranges ALWAYS passed by value.
	size_t ValueLength = value.length();

	return (MinLength <= ValueLength && ValueLength <= MaxLength);
}





bool ValidateStringLength(const string& value, size_t StringLength) // same comment
{
	return (value.length() == StringLength);
}




double ReadDoubleNumber(const string& message)   // pass by constant reference.
{
	double number;  // what's returned.

	cout << message;
	cin >> number;
	cout << endl;

	return number;
}



bool ValidatePositiveDouble(const double& number) // pass by cosntant reference
{
	return (number > 0);
}



stClientInfo ReadClientInfo()
{   // ranges and messages were added later when we needed to.

	string MsgAccountNumber = "Enter Account Number: ";
	string MsgPinCode = "Enter pin Code (Must be 4-digit): ";
	string MsgName = "Enter name : ";
	string MsgPhoneNumber = "Enter Phone Number(10 to 13 digits): ";
	string MsgAccountBalance = "Enter AccountBalance: ";

	short MinLengthAccountNumber = 2;
	short MaxLengthAccountNumber = 12;

	short PinCodeLength = 4;

	short MinLengthName = 2;
	short MaxLengthName = 30;

	short PhoneNumberMinLength = 10;
	short PhoneNumberMaxLength = 13;
	stClientInfo ClientInfo;  // the next natural step of declaring a variable of the structure user-defined data type.

	do
	{
		ClientInfo.AccountNumber = ReadStringValue(MsgAccountNumber);  // "ClientInfo.AccountNumber" is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidateStringInRange(ClientInfo.AccountNumber, MinLengthAccountNumber, MaxLengthAccountNumber));



	do
	{
		ClientInfo.PinCode = ReadStringValue(MsgPinCode);  // 'ClientInfo.PinCode' is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidateStringLength(ClientInfo.PinCode, PinCodeLength)); // in here, the length of the pincode must be, for example, 4 digits.


	do
	{

		ClientInfo.name = ReadStringValue(MsgName); // 'ClientInfo.name' is to be IMMEDIATELY validated against the range, in the while conditiopn.

	} while (!ValidateStringInRange(ClientInfo.name, MinLengthName, MaxLengthName));



	do
	{
		ClientInfo.PhoneNumber = ReadStringValue(MsgPhoneNumber); // 'ClientInfo.PhoneNumber' is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidateStringInRange(ClientInfo.PhoneNumber, PhoneNumberMinLength, PhoneNumberMaxLength));  // to validate that the phone number is anywhere from 10 to 13 digits (country code is anywhere from 1 to 3 digits).


	do
	{

		ClientInfo.AccountBalance = ReadDoubleNumber(MsgAccountBalance);  // 'ClientInfo.AccountBalance' is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidatePositiveDouble(ClientInfo.AccountBalance)); // range not included its value is NOT instrinsic (zero).


	// The variable 'ClientInfo' of the structure user-defined data type is now initialized with a single record.

	return ClientInfo;
}



string ConvertRecordToLine(const stClientInfo& ClientInfo, const string& delimiter = "//#//")  // pass by constant reference.
{                                              // the optional parameter is IMPORTANT as the delimiter is expected to be '//#//' as it eliminates potential serious problems
	string RecordLine; // what's returned.       // , and if a different delimiter to be used, then include it as a 2nd argument in the calling function.

	RecordLine += ClientInfo.AccountNumber + delimiter;
	RecordLine += ClientInfo.PinCode + delimiter;
	RecordLine += ClientInfo.name + delimiter;
	RecordLine += to_string(ClientInfo.AccountBalance);  // WARNING- if you forget to convert double to string, then a weird character will be saved to the line in the file.

	return RecordLine;

	/* a sample of how a RecordLine looks like :

	0000000000//#//1234//#//Ahmad El-Aina//#//123456.000000

	*/
}


void ReadDataToFile(const string& FileName, const string& RecordLine)  // pass by constant reference.
{
	fstream file; // creating an object of the fstream class in order to access all of its public methods.

	file.open(FileName, ios::out | ios::app); // open the file (client.txt that's stored in FileName var) in write-append mode.
	// CRUCIAL: opening the file in write-mode (ios::out) will cause each record line already saved in the file to be deleted every single time the file is opened in order to save anew record line.

	if (file.is_open())  // ensuring that the file is already open before proceeding 
	{
		file << RecordLine << endl;
		// NOW IMMEDIATELY close the file after finishing writing to it
		file.close();
	}
}



void CreateSingleRecordAndSaveToFile()
{

	stClientInfo ClientInfo = ReadClientInfo();
	/*                  |
						|---> // added at the end, after finishing typing the "return" keyword of the implementing function.*/

						// The structure user-defined data type variable is now initialized with a single record.

	ReadDataToFile("client.txt", ConvertRecordToLine(ClientInfo)); // for the 2nd argument: an optional delimiter param of //#// is used in the implementation of this function.

}


char ReadCharacterInRange_YN(const string& message)  // pass by const. ref.  
{
	// this time I will do a quick straight-forward implementation.
	char character; // what's returned.

	do
	{
		cout << message;

		cin >> character;  // remember that getline() is ONLY & ONLY for strings.
		cout << endl;

	} while (character != 'Y' && character != 'y' && character != 'N' && character != 'n');

	// evaluates to true if the user enters anything but Y y N or n

	return character;
}



enYesOrNo CastToEnumFromChar(const char& character) // pass by const. ref.
{
	return (enYesOrNo)character;
}


bool IsToAddMore(const enYesOrNo& EnumCharacter)   // pass by const. ref.
{
	switch (EnumCharacter)
	{

	case enYesOrNo::Yes:    // = 'Y' which is the raw itegral value that we NEVER care about (& that is why we ONLY use its label that's the enumration constant(enumerator)).
		return true;

	case enYesOrNo::yes:
		return true;

	case enYesOrNo::No:
		return false;

	case enYesOrNo::no:
		return false;

	default:
		cout << "A programming error occurred - The variable 'EnumCharacter' contains some unexpected behaviour";
		return false;
	}

}

void CreateRecordsAndSaveToFile()
{

	bool AddMore;

	do
	{
		CreateSingleRecordAndSaveToFile();


		// Later implement all the steps for the user response portion.

		char character = ReadCharacterInRange_YN("Client Added Successfully, do you want to add more clients ?( Y/y or N/n): ");
		// so  Y or y or N or n  of char sata type is stored into the variable 'character'

		// now, we need to convert, for example, y of the char data type  to y of the enYesOrNo enum data type
		 // so we can eventually compare it in a switch statement against the enumeration constants(enumerators) that that are included in the enum creation step above.
		enYesOrNo EnumCharacter = CastToEnumFromChar(character);

		AddMore = IsToAddMore(EnumCharacter);

	} while (AddMore);

}



int main()
{

	CreateRecordsAndSaveToFile();

	return 0;
}
