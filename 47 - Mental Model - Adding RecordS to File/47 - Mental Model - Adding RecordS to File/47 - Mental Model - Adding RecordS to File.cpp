

// This Mental Model is for adding records to file
// The program structure, fior this problem, is the actual mental model.
// PRE-REQUISITE:    45 - Mental Model-ConvertRecordToDataLine().cpp



//  INDEPENDANT & Separate: First, FULLY understand the following utility:
/****************************************************************************************************************/
	void CreateSingleRecordAndSaveToFile()
    {

	 stClientInfo ClientInfo = ReadClientInfo();
	/*                  |
						|---> // added at the end, after finishing typing the "return" keyword of the implementing function.*/

						// The structure user-defined data type variable is now initialized with a single record.

     ReadDataToFile("client.txt", ConvertRecordToDataLine(ClientInfo)); // for the 2nd argument: an optional delimiter param of //#// is used in the implementation of this function.

     }
/****************************************************************************************************************/


/*

 Problem (solved in the next file tutorial):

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




// *** 1- Start by coding the enum user-defined data type portion(For example):******************

enum enYesOrNo { Yes = 'Y', yes = 'y', No = 'N', no = 'n' };


// *** 2- Then, immediately, ask yourself whether it's possible to code the structure user-defined data part (for example):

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
stClientInfo ReadClientInfo()

{   // Reminder:  Messages & Ranges are to be added later at the end when we need to.

	stClientInfo ClientInfo;  // the next natural step of declaring a variable of the structure user-defined data type.

	do
	{
		ClientInfo.AccountNumber = ReadStringValue(msg);  // "ClientInfo.AccountNumber" is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidateStringInRange(ClientInfo.AccountNumber, MinLengthAccountNumber, MaxLengthAccountNumber));



	do
	{
		ClientInfo.PinCode = ReadStringValue(msg);  // 'ClientInfo.PinCode' is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidateStringLength(ClientInfo.PinCode, PinCodeLength)); // in here, the length of the pincode must be, for example, 4 digits.


	do
	{

		ClientInfo.name = ReadStringValue(msg); // 'ClientInfo.name' is to be IMMEDIATELY validated against the range, in the while conditiopn.

	} while (!ValidateStringInRange(ClientInfo.name, MinLengthName, MaxLengthName));



	do
	{
		ClientInfo.PhoneNumber = ReadStringValue(msg); // 'ClientInfo.PhoneNumber' is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidateStringInRange(ClientInfo.PhoneNumber, PhoneNumberMinLength, PhoneNumberMaxLength));  // to validate that the phone number is anywhere from 10 to 13 digits (country code is anywhere from 1 to 3 digits).


	do
	{

		ClientInfo.AccountBalance = ReadDoubleNumber(msg);  // 'ClientInfo.AccountBalance' is to be IMMEDIATELY validated against the range, in the while condition.

	} while (!ValidatePositiveDouble(ClientInfo.AccountBalance)); // range not included its value is NOT instrinsic (zero).


	return ClientInfo;

	// and then you implement these functions above off course.
	 // ranges and messages are to be added later when we need to.
}


// Now, in main(), you will have:

int main()
{

	CreateRecordsAndSaveToFile();

	return 0;
}


// Where the implementation of CreateRecordsAndSaveToFile() is:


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




// CRUCIAL: *** Where the implementation of CreateSingleRecordAndSaveToFile() is:


void CreateSingleRecordAndSaveToFile()
{

	stClientInfo ClientInfo = ReadClientInfo();
	/*                  |
						|---> // added at the end, after finishing typing the "return" keyword of the implementing function.*/

						// The structure user-defined data type variable is now initialized with a single record.

	ReadDataToFile("client.txt", ConvertRecordToLine(ClientInfo)); // for the 2nd argument: an optional delimiter param of //#// is used in the implementation of this function.

}


// and you continue from there.
// Again, this example is solved in the next tutiorial file.