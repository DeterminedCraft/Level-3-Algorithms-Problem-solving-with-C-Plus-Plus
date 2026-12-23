
#include <iostream>
using namespace std;

/* Mental Model:  ** Deleting a record FROM FILE by a unique identifier **
   
   Example: Deleting a record FROM FILE by Account Number or Pin Code or etc. */
   

                     

/* Elaboration:

 Assume that you have a.txt file already existing in your system :

 ┌──────────────────────────────────────────────────────────────────────────────┐
 │ clients.txt                                                                  │
 ├──────────────────────────────────────────────────────────────────────────────┤
 │                                                                              │
 │ 145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000           │
 │ 65A3//#//5711//#//Ada Nissan//#//519-744-3298//#//189345.000000              │
 │ 6T1//#//6711//#//Mohammad Hadhood//#//521-890-4399//#//45000.000000          │
 │                                                                              │
 └──────────────────────────────────────────────────────────────────────────────┘

 And that you want to delete client FROM FILE by AccountNumber :


 ***Example 1:                                               ***Example 2:

    Please enter AccountNumber ? : 6T1                          Please enter AccountNumber ? B33

    The following are the client details :                      Client with Account Number(B33) Not Found!

    Account Number : 6T1
    Pin Code : 6711
    Name : Mohammed Abu - Hadhoud
    Phone : 521 - 890 - 4399
    Account Balance : 45000.000000

    Are you sure you want delete this client ? y / n ? y

    Client Deleted Successfully.  // and then the program terminates.                                          */

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*  Here is the Mental model :

   #1:
      Regardless of what the problem is, we've a .txt file.
     So, the first instinct is to "load the data lines from the file and to the vector"
     so that the vector will contain 3 records.
     Where each record is represented by the dataline (minus the delimiter off course).

     This is done with LoadDataLinesFromFileToVector()
     but before that, a structure user-defined data type is to be created 
     where the next natural step of declaring a variable of it is NEITHER done inside main() NOR inside a reading function of the structure user-defined
     data type that returns this variable (just keep on coding and such step will pop up naturally).



     #2: 
        A- You mark the record for deletion:
        Inside the structure user-defined data type creation step, create the member variable:

        bool MarkForDelete = false.

        B- Call DeleteRecordFromFileByUniqueAttribute(AccountNumber, vRecordsClients) 
           // 1st argument: the unique attribute the reading function returns 
           // 2nd argument: what LoadDataLinesFromFileToVector() returns.

           where its implementation contains: - MarkRecordForDeleteByUniqueAttribute(AccountNumber, vRecordsClients) 
                                                 // by iterating through the records in vector.
                                              
                                              - WriteDataToFile():
                                                 Iterating through the vector 
                                                 where for each record with 'MarkForDelete = false',
                                                 you CovertRecordToDataLine() and immediately write it to file.



                                                           
            
            /*/////////////////////////  Here is the MAIN() structure: //////////////////////////
             
             
             int main()
             {

              vector <sClient> vClients = LoadDataLineFromFileToVector(ClientsFileName);
/*                                |
                                  |------->  // added at the very end, after writing the "return" keyword of the implementing function. */

              // The vector variable "vClients" is now initialized with records (each record is the dataline in file minus the delimiter off course).

              string AccountNumber = ReadAccountNumber("Please enter AccountNumber ?");
              /*                             |
                                             |------->  // added at the very end, after writing the "return" keyword of the implementing function. */
              

              DeleteClientByAccountNumber(AccountNumber, vClients);
              
              
              return 0;
             }
            








