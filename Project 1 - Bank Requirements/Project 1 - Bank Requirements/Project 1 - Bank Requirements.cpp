
// These are the requirements for this CRUD operations project along with their sample outputs:


/*
 ==================================================
                  Main Menu Screen
 ==================================================
      [1] Show Client List.
      [2] Add New Client.
      [3] Delete Client.
      [4] Update Client Info.
      [5] Find Client.
      [6] Exit.
 ==================================================
 Choose what do you want to do? [1 to 6]? :

 


 *****************************************************************************************************************************
 *****************************************************************************************************************************
 
 
 Sample Output:

 Choose what do you want to do? [1 to 6]? : 1

  
                         Client List (6) Client(s).

--------------------------------------------------------------------------------

| Account Number | Pin Code | Client Name              | Phone    | Balance

--------------------------------------------------------------------------------

| A150           | 1234     | Mohammed Abu-Hadhoud     | 07333232 | 12500
| A151           | 1234     | Ali Fadi                 | 07555552 | 2000
| A152           | 1234     | Maher Ahmed              | 666666   | 5000
| A153           | 1234     | Omar Mohammed            | 77777    | 9500
| A154           | 1234     | Ali Maher                | 5555882  | 544
| A300           | 1234     | Hilal Ahmed              | 07929992 | 6500

--------------------------------------------------------------------------------


Press any key to go back to Main Menue...

 // Instructor Hint on how to implement it:
 
 // cout << "Press any key to go back to Main Menue..."
 // Followed by system("pause")  so that the system pauses 
 // where then if you press any key, you'll be taken to the "Main Menu Screen" shown on top.


 *****************************************************************************************************************************
 *****************************************************************************************************************************   
  



 Sample Output:

 Choose what do you want to do? [1 to 6]? : 2

 
 --------------------------------------------------
            Add New Clients Screen
 --------------------------------------------------
 Adding New Client:

 Enter Account Number? A150

 Client with [A150] already exists, Enter another Account Number? A400
 Enter Pincode? 1234
 Enter Name? Alia Ahmed
 Enter Phone? 89388383
 Enter AccountBalance? 3000

 Client Added Successfully, do you want to add more clients? Y/N? n



 Press any key to go back to Main Menu...






*****************************************************************************************************************************
*****************************************************************************************************************************


 Sample Output:

 Choose what do you want to do? [1 to 6]? : 1


                         Client List (7) Client(s).

--------------------------------------------------------------------------------

| Account Number | Pin Code | Client Name              | Phone    | Balance

--------------------------------------------------------------------------------

| A150           | 1234     | Mohammed Abu-Hadhoud     | 07333232 | 12500
| A151           | 1234     | Ali Fadi                 | 07555552 | 2000
| A152           | 1234     | Maher Ahmed              | 666666   | 5000
| A153           | 1234     | Omar Mohammed            | 77777    | 9500
| A154           | 1234     | Ali Maher                | 5555882  | 544
| A300           | 1234     | Hilal Ahmed              | 07929992 | 6500
| A400           | 1234     | Alia Ahmed               | 89388383 | 3000

--------------------------------------------------------------------------------


Press any key to go back to Main Menue...

 

 


*****************************************************************************************************************************
*****************************************************************************************************************************

 Sample Output:

 Choose what do you want to do? [1 to 6]? : 3


  -----------------------------------------
         Delete Client Screen
 -----------------------------------------

 Please enter AccountNumber? 4

 Client with Account Number (4) is Not Found!

 Press any key to go back to Main Menue...
    



*****************************************************************************************************************************
*****************************************************************************************************************************

 Sample Output:

 Choose what do you want to do? [1 to 6]? : 3


 
 ------------------------------------------
           Delete Client Screen
 ------------------------------------------

 Please enter AccountNumber? A400

 The following are the client details:
 ------------------------------------------
 Accout Number: A400
 Pin Code      : 1234
 Name          : ALia Ahmed
 Phone         : 89388383
 Account Balance: 3000
 ------------------------------------------

 Are you sure you want delete this client? y/n ? y

 Client Deleted Successfully.

 Press any key to go back to Main Menue...



 *****************************************************************************************************************************
 *****************************************************************************************************************************

 Sample Output:

 Choose what do you want to do? [1 to 6]? : 1

 
                          Client List (6) Client(s).

 --------------------------------------------------------------------------------

 Accout Number | Pin Code | Client Name              | Phone    | Balance

 --------------------------------------------------------------------------------

 A150          | 1234     | Mohammed Abu-Hadhoud     | 07333232 | 12500
 A151          | 1234     | Ali Fadi                 | 07555552 | 2000
 A152          | 1234     | Maher Ahmed              | 666666   | 5000
 A153          | 1234     | Omar Mohammed            | 77777    | 9500
 A154          | 1234     | Ali Maher                | 5555882  | 544
 A300          | 1234     | Hilal Ahmed              | 07929992 | 6500

 --------------------------------------------------------------------------------

 Press any key to go back to Main Menue...







 *****************************************************************************************************************************
 *****************************************************************************************************************************

 Sample Output:

 Choose what do you want to do? [1 to 6]? : 4

 
 ------------------------------------------
        Update Client Info Screen
 ------------------------------------------

 Please enter AccountNumber? A151

 The following are the client details:
 ------------------------------------------
 Accout Number: A151
 Pin Code      : 1234
 Name          : Ali Fadi
 Phone         : 07555552
 Account Balance: 2000
 ------------------------------------------

 Are you sure you want update this client? y/n ? y

 Enter PinCode? 7777
 Enter Name? Ali Ahmed Fadi Jamil
 Enter Phone? 999999
 Enter AccountBalance? 4000

 Client Updated Successfully.

 Press any key to go back to Main Menue...










 *****************************************************************************************************************************
 *****************************************************************************************************************************

 Sample Output:

 Choose what do you want to do? [1 to 6]? : 1

 
                          Client List (6) Client(s).

 --------------------------------------------------------------------------------

 | Accout Number | Pin Code | Client Name              | Phone    | Balance

 --------------------------------------------------------------------------------

 | A150          | 1234     | Mohammed Abu-Hadhoud     | 07333232 | 12500
 | A151          | 7777     | Ali Ahmed Fadi Jamil     | 999999   | 4000
 | A152          | 1234     | Maher Ahmed              | 666666   | 5000
 | A153          | 1234     | Omar Mohammed            | 77777    | 9500
 | A154          | 1234     | Ali Maher                | 5555882  | 544
 | A300          | 1234     | Hilal Ahmed              | 07929992 | 6500

 --------------------------------------------------------------------------------

Press any key to go back to Main Menue...




 *****************************************************************************************************************************
 *****************************************************************************************************************************

 Sample Output:

 Choose what do you want to do? [1 to 6]? : 5

 
 ------------------------------------------
           Find Client Screen
 ------------------------------------------

 Please enter AccountNumber? A700

 Client with Account Number[A00] is not found!

 Press any key to go back to Main Menue...







 *****************************************************************************************************************************
 *****************************************************************************************************************************

 Sample Output:

 Choose what do you want to do? [1 to 6]? : 5


 
 ------------------------------------------
           Find Client Screen
 ------------------------------------------

 Please enter AccountNumber? A151

 The following are the client details:
 ------------------------------------------
 Accout Number: A151
 Pin Code      : 7777
 Name          : Ali Ahmed Fadi Jamil
 Phone         : 999999
 Account Balance: 4000
 ------------------------------------------

 Press any key to go back to Main Menue...







 *****************************************************************************************************************************
 *****************************************************************************************************************************

 Sample Output:

 Choose what do you want to do? [1 to 6]? : 6


------------------------------------------
          Program Ends :-)
------------------------------------------








*/

















