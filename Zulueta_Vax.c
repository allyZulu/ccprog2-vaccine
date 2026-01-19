/*
This is	to certify that this project is my own work, based on	my personal efforts in studying	and applying the concepts learned. 
I have constructed the functions and their respective	algorithms and corresponding code by myself. The program was run, tested, 
and debugged	by my own efforts. I further certify that I have not copied in part or whole or otherwise plagiarized
the work of other students and/or persons.

Alliyah Gaberielle D. Zulueta, DLSU ID# 12209309
*/
#include <stdio.h>    
#include <string.h>     
#include <conio.h>  
#include <stdlib.h>
#include <unistd.h> // for sleep function 
#include "header_file.h"


int main()
{
	int menu; // main menu
	int vaxmenu, appmenu; // vaccine reg menus
	int datamenu, dm_user, dm_app, dm_chatbot, dm_export, dm_import; // data management menus 
	int login, dm_login; // login of user and admin 
	int admin_login = 1;
	
	int user_index = 0; // index of the structure 
	int app_index = 0;	// index of application 
	int chat_index = 0;	// index of chat 
	
	int AppID; 	// temp app id
	int Add;	// to stop the loop in Data management
	int ID;		// temp user ID
	int partner;	// find the pair of the appID == (the userID) 
	int program = 1; // help loop the program 
	
	// file handling 
	FILE *question_file = 0;
	FILE *import_file = 0;
	FILE *export_file = 0;	
	
	// structures 
	struct input user[MAX];
	str100 questions[QUESTION];
	str100 answer[QUESTION];
	
    //structure for admin
	struct admin admin1;
	admin1.ID = 1001;
	strcpy(admin1.PW, "ALLIYAH");

	/*/////////////////////////////////////////////////////////////////////////////
			Admin will import the chatbot so the user can easily use vaccibot	
	*/////////////////////////////////////////////////////////////////////////////////

	printf("\n NOTE: Admin needs to set up before the usage of this program\n");
	printf("\n NOTE: Admin needs to import the chatbot \n\n");
	chat_index = import_Questions(question_file, questions, answer, chat_index);
	sleep(1);
	printf("\n Success: Chatbot is now ready to operate, program is ready for use");
	printf("\n Note: System will now clear the screen for the user's use");
	sleep(2);
	system("CLS");

	OpeningMsg(); 		// opening message 
	MainPage();			// main page 
	Switching(&menu);
	while((program = 1)) // will run if program = 1
	{		
	
		/*////////////////////////////////////////////////////////////
		 
		 			VACCINATION REGISTRATION
		
		*////////////////////////////////////////////////////////////
		if(menu == 1)
		{
			VaccineRegMenu(); 		// vaccine registration menu  
			Switching(&vaxmenu);
			
				/*/////////////////////////////////
					 user registration request
				*//////////////////////////////////
				if(vaxmenu == 1)  
				{// start if 
				
					SampleUser(); // sample of registration
					sleep(1); 	  // delays program 
					printf("\n == REGISTER HERE ==\n");
					USER_REGISTRATION(user, &user_index);
					user_index++;		// increment index 
					
				}// end if
				
				/*///////////////////////////////////////////
							VACCINATION APPOINTMENT
				*/////////////////////////////////////////////
				else if(vaxmenu == 2)
				{
					printf("\n == USER REGISTRATION LOGIN == \n\n");
					login = UserRegister(user,user_index);  // login of userID
					if(login == -1)
						program = 0;
						
					if (vaxmenu == 2 && login != -1) // access appointment request
					{
						VaxAppointment();		// vaccine appointment 
						Switching(&appmenu);
							
							switch(appmenu)
							{
								/*///////////////////////////////////////////
											APPOINTMENT REQUEST 
								*/////////////////////////////////////////////
								case 1: 
									SampleAppointment();
									USER_APPOINTMENT(user, &app_index);
									break;
									
								/*///////////////////////////////////////////
											 MANAGE APPOINTMENT 
								*/////////////////////////////////////////////
								case 2:
									ManageAppointment(user, &app_index, vaxmenu, dm_app);									
									break;
								
								/*///////////////////////////////////////////
												EXIT MENU 
								*/////////////////////////////////////////////
								case 3: 
									break;	
							}
					}
				}
				/*/////////////////////////////////
							CHATBOT 
				*//////////////////////////////////
				else if(vaxmenu == 3) 
				{
					VACCIBOT(questions,answer, chat_index);
					VaccineRegMenu();
					Switching(&vaxmenu);	
				}
				
				/*/////////////////////////////////
					 		EXIT PROGRAM
				*//////////////////////////////////
				else if(vaxmenu == 4) 
				{
					MainPage();
					Switching(&menu);	
				}
					
				/*////////////////////////////////////////////////////////////
					IF THE USER INPUT SOMETHING THAT IS NOT IN THE VAX REG
				*/////////////////////////////////////////////////////////////
				else
				{
					printf("\n Error: Input is not recognized by the system, try again\n\n");	
					VaccineRegMenu();
					Switching(&vaxmenu);
				}
		}
	/*///////////////////////////////////////////////////////////
		 
		 			DATA MANAGEMENT MENU
		
	*////////////////////////////////////////////////////////////
		if(menu == 2) 
		{
			if(admin_login == 1)  
			{
			/*/////////////////////////////////
				 	ADMIN LOGIN
			*/////////////////////////////////
			printf("\n == DATA MANAGEMENT LOGIN == \n\n"); // log in of admin
			dm_login = AdminLogIn(admin1);
			if(dm_login != 1)	// terminates the program if there are 3 attempts 
				program = 0;

				admin_login--; // makes sure login wont happen everytime 
			}
				
			/*/////////////////////////////////////////
				 ACCESS DATA MANAGEMENT WITH LOG IN 
			*///////////////////////////////////////
			if(menu == 2 && login != -1) 
			{
				
				DataManageMenu();
				Switching(&datamenu);
				switch(datamenu)
				{
					/*////////////////////////////////////////////////
						READ EDIT VIEW ADD EXIT USER REGISTRATION
					*///////////////////////////////////////////////////
					case 1: 
						printf("\n == USER REGISTRATION ==");
						DM_choices();
						Switching(&dm_user);
						switch(dm_user)
						{
							case 1: // add new user register 
								do{
									printf("\n == ADD NEW USER REGISTER HERE ==\n");
									USER_REGISTRATION(user, &user_index);
									user_index++;
									printf("\n Press 1 to add a new User");
									printf("\n Press any key to exit");
									printf("\n Enter key: ");     
									scanf("%d", &Add);	
									printf("\n");
								}while(Add == 1);
								Add = 0;
							
								break;
							case 2: // view user register 
								ViewUser(user, user_index);
							
								break;
							case 3: // edit user register 
								EditUser(user,&user_index);
								break;
							case 4: // delete user register 
								do{
									
									printf("\n Enter UserID: ");
									scanf("%d",&ID);
									ID = SearchUserID(ID, user_index, user);
			
									if(ID != -1)
										DeleteUser(user,ID); 
									else 
										printf("\n Error: UserID does not exist\n");
										
									printf("\n Press 1 to delete another UserID");
									printf("\n Press any key to exit");
									printf("\n Enter key: ");
									scanf("%d", &Add);	
								
								}while(Add == 1);
								Add = 0;
								
								break;
							case 5: // exit 
								
								break;
						}
						break;
						
					/*////////////////////////////////////////////////
						 READ EDIT VIEW ADD EXIT APPOINTMENT
					*///////////////////////////////////////////////////
					case 2: // appointment
						printf("\n == APPOINTMENT REGISTRATION ==");
						DM_choices();
						Switching(&dm_app);
						switch(dm_app)
						{
							case 1: // add appointment registration
								do{
									printf("\n == ADD APPOINTMENT ==\n\n");
								
									printf("\n Appointment Registration (Enter UserID): ");
									scanf("%d", &ID);
									ID = SearchAppID(ID, app_index,user);
									if(ID != -1)
										AddAppointment(user, &app_index, ID,app_index);  
									else 
										printf("\n Error: UserID does not exist\n");	
									
									printf("\n Press 1 to delete another UserID");
									printf("\n Press any key to exit");
									printf("\n Enter key: ");
									scanf("%d", &Add);
									printf("\n\n");
								}while(Add == 1);
									Add = 0;
								break;
							case 2: //view appointment registration
								ViewAppointment(user, app_index);
								break;
							case 3: // edit appointment registration
								do{
							
									printf("\n Enter AppID: ");
									scanf("%d", &AppID);
								
									//searches for the userID
									partner = SearchAppID(AppID, user_index, user);		
									if(partner != -1)
										EditAppointment(user, &partner, dm_user); 
									else 
										printf("\n Error: AppID does not exist\n");
									
									printf("\n Press 1 to edit another Appointment");
									printf("\n Press any key to exit");
									printf("\n Enter key: ");
									scanf("%d", &Add);	
									printf("\n\n");
								}while(Add == 1);
									Add = 0;
								break;
							case 4: // delete appointment registration
								do{
								
									printf("\n Enter AppID: ");
									scanf("%d",&AppID);
								
									AppID = SearchAppID(AppID, app_index, user);	 
			
									if(AppID != -1)
										CancelAppointment(user, app_index);
									else 
										printf("\n Error: UserID does not exist\n");
										
									printf("\n Press 1 to delete another UserID");
									printf("\n Press any key to exit");
									printf("\n Enter key: ");
									scanf("%d", &Add);	
									
								}while(Add == 1);
									Add = 0;
								break;
							case 5: // exit appointment registration
								break;
						}
						break;
						
					/*////////////////////////////////////////////////
							READ EDIT VIEW ADD EXIT CHATBOT
					*///////////////////////////////////////////////////
					case 3: 
						printf("\n == CHATBOT MENU ==");
						DM_choices();
						Switching(&dm_chatbot);
						switch(dm_chatbot)
						{
							case 1: // add chatbot set
								chat_index = AddChatbot(questions,answer,chat_index);

								break;  
							case 2: //view chatbot set
								ViewChatbot(questions, answer,chat_index);
							
								break;
							case 3: // edit chatbot set
								EditChatbot(questions, answer, chat_index);
							
								break;
							case 4: // delete chatbot set
								chat_index = CancelChatbot(questions, answer, chat_index);
							
								break;
							case 5: // exit chatbot set
								break;
						}
						break;
						
					/*////////////////////////////////////////////////
										EXPORT FILES
					*///////////////////////////////////////////////////
					case 4: 
						Export_Menu();
						Switching(&dm_export);
						switch(dm_export)
						{
							case 1: //user registration
								printf("\n Success: User data has been exported");
								Append_User(user, import_file, user_index);
								break;
							case 2: // appointment
								printf("\n Success: Appointment data has been exported");
								Append_App(user, export_file, app_index);
							
								break;
							case 3: // chatbot
								printf("\n Success: Chatbot data has been exported");
								Append_Chat(questions, answer, export_file, chat_index, user);
					
								break;
								
							case 4: // exit to data management  
								break; 
						}
						break;
					
					/*////////////////////////////////////////////////
										IMPORT FILES  
					*///////////////////////////////////////////////////
					case 5: 
						ImportMenu();
						Switching(&dm_import);
						switch(dm_import)
						{
							case 1: // user registration 
								user_index = ImportUser(user, import_file, user_index);
								break;
							case 2: // appointment registration
								app_index = Import_Appointment(user,import_file,&app_index, user_index);
								break;
							case 3: // chatbot
								chat_index = import_Questions(question_file, questions, answer, chat_index);
								break;
							default: // exit to dm 
								break;
						}
						break;
					
					/*////////////////////////////////////////////////
							EXIT FILES AND EXPORT EVERYTHING 
					*///////////////////////////////////////////////////
					
					case 6: // exit program and export all files 
						do{
							Append_App(user, export_file, app_index);
							Append_User(user, import_file, user_index);
							Append_Chat(questions, answer, export_file, chat_index, user);
							printf("\n Note: All data has been exported, the program can now be terminated");
							dm_export = 0;
						}while(dm_export != 0);
					
						if(Terminated_Program() == 0)
						{
							program = 0;
							return 0;	
						}
						break;	
				}
			}
		}
			
		/*////////////////////////////////////////////////
				EXIT THE PROGRAM BY RETURNING 0 
		*///////////////////////////////////////////////////
		if(menu == 3)
		{
			OpeningMsg();
			printf("\n Note: Thank you for using our program!!");	
			sleep(1);
			printf("\n Note: The program will now be terminated!!");
			sleep(1);
			return 0;	
		}
		/*////////////////////////////////////////////////
			IF THE USER INPUT THAT'S NOT IN THE CHOICES
		*///////////////////////////////////////////////////
		if(menu != 1 && menu != 2 && menu != 3)
		{
			printf("\n Error: The system does not recognize your input, try again\n\n");
			MainPage();
			Switching(&menu);
			
		}	
	}
	
	return 0;
}
