//library definitions
#include <stdio.h>    
#include <string.h>     
#include <conio.h>  
#include <stdlib.h>
#include <unistd.h>

#define MAX 100  // number of max users the program can take 
#define QUESTION 50 // max question and answers from chatbot 

// typedef for strings 
typedef char str6[7];
typedef char str11[12]; 
typedef char str10[11];
typedef char str20[21];
typedef char str30[31];
typedef char str100[101];
typedef char str20[21];

// structure for admin information 
struct admin
{
    int ID;
    str10 PW;
} admin1;

// structure for vaccine dose
struct dose
{
    str10 Vax;
    str10 Location;
    str10 dosedate;
};

// structure for vaccine application 
struct Application
{
    int appID;
    str20 Name;
    str10 Location;
    str10 Vax;
    str11 Date;
    str6 time;  
    str10 dose;
    str10 type;
    int deleted_application;
}user1;

// structure for user registration 
struct input
{
    int UserID;
    str10 Pw;
    str20 Name;
    str30 Address; 
    str11 Contact;
    str10 Sex;
    struct dose one;
    struct dose second;
    struct dose third;
    struct Application user1;
    int deleted_user;
};

void 
OpeningMsg()
{
	printf("\n\n VACCINATION REGISTRATION WITH CHATBOT APP\n");
	printf("\n This program is made by: Alliyah Gaberielle Zulueta\n\n"); 
}


void 
MainPage()
{
	printf("\n == MAIN MENU == \n\n");
	printf("\n [1] Vaccination Registration Menu");
	printf("\n [2] Data Management Menu");
	printf("\n [3] Exit Program");
}

void VaccineRegMenu()
{
	printf("\n == VACCINE REGISTRATION MENU == \n\n");
	printf("\n [1] User Registration");
	printf("\n [2] Vaccination Appointment");
	printf("\n [3] Chatbot (FAQs)");
	printf("\n [4] Exit");
}

void 
VaxAppointment() 
{
	printf("\n == VACCINE APPLICATION == \n");
	printf("\n [1] Appointment Request");
	printf("\n [2] Manage Appointment Menu"); 
	printf("\n [3] Exit Menu");
}

void 
DataManageMenu() 
{
	printf("\n == DATA MANAGEMENT MENU == \n\n");
	printf("\n [1] User");
	printf("\n [2] Appointment");
	printf("\n [3] Chatbot");
	printf("\n [4] Export");
	printf("\n [5] Import");
	printf("\n [6] Exit Menu");
}

void 
ChatbotMenu() 
{
	printf("\n == CHATBOT MENU == \n\n");
	printf("\n [1] View All Questions and Answers");
	printf("\n [2] Add Questions and Answers");
	printf("\n [3] Edit Questions and Answers");
	printf("\n [4] Delete Questions and Answers");
	printf("\n [5] Exit Menu");
}

void 
ImportMenu()
{
	printf("\n == IMPORT FILE == \n");
	printf("\n [1] User");
	printf("\n [2] Appointment");
	printf("\n [3] Chatbot");
	printf("\n [4] Exit Menu");
}

void 
Export_Menu()
{
	printf("\n == EXPORT FILE == \n");
	printf("\n [1] User");
	printf("\n [2] Appointment");
	printf("\n [3] Chatbot");
	printf("\n [4] Exit Menu");
}

void 
DM_choices()
{
	
	printf("\n [1] Add");
	printf("\n [2] View");
	printf("\n [3] Edit");
	printf("\n [4] Delete");
	printf("\n [5] Exit\n");
}

void 
Switching(int *ptr)
{
	printf("\n\n Enter your Choice: ");
	scanf("%d", &(*ptr));
}

void 
SampleUser()
{
	printf("\n == REGISTRATION SAMPLE == \n\n");
	printf("\n UserID:....................1001");
	printf("\n Password:..................*****");
	printf("\n Name:......................Juan Dela Cruz");
	printf("\n Address:...................2401 Taft Ave, Malate, Manila ");
	printf("\n Contact:...................09152716285");
	printf("\n Sex:.......................Male/Female");
	printf("\n First Dose (YYYY-MM-DD):...2023-02-16");
	printf("\n First Dose Vaccine:........Moderna");
	printf("\n First Dose Location:.......Makati\n\n");
}


int 
UniqueID(struct input user[], int key)
{
    int i, notUnique = 0;
    for(i=0; i < MAX; i++)
    {
        if(user[i].UserID == key && (user[i].UserID == 1001 || user[i].UserID == 1002))
            notUnique++;
	}
    return notUnique;
}

int 
IDValidity(int ID)
{
    int valid = 0;
    
    if(ID >= 1000 && ID <=2000000)
        valid++;
        
    return valid;
}

int 
UserID(struct input user[], int *i) 
{
    do {
        printf("\n\n UserID: ");
        scanf("%d", &user[*i].UserID);
        
        if((UniqueID(user, user[*i].UserID)) != 0 || IDValidity(user[*i].UserID) == 0)
            printf("\n Error: UserID already exist or invalid, try again.");
        
    } while((UniqueID(user, user[*i].UserID)) != 0|| IDValidity(user[*i].UserID) == 0);
    
    return user[*i].UserID;
}

void 
Password(str10 password) 
{
	int i = 0; 
	int Valid = 1;
	
	printf("\n Password: ");
	do{
		password[i] = getch();		
		if(password[i] == '\r')
			Valid = 0;
	
		else
		{
			printf("*");
			i++;			
		}
		
	}while(Valid);
	password[i] = '\0';
	
}

char* 
UserPassword(struct input user[], int *i)
{
	int length;
	int valid; 

	do{
		valid = 0;
		Password(user[*i].Pw);
		length = strlen(user[*i].Pw);
	
		if(length < 5)
		{
			printf("\n Error: Password is too weak, try agian");
			valid = 1;
		}
		if(length > 10)
		{
			printf("\n Error: Password is too long, try again");
			valid = 1;
		}
		
	}while(valid == 1);
	return user[*i].Pw;
}


void 
UserName(struct input user[], int *i) // USER NAME 
{
	int valid = 0;
	int length;
	do{
		valid = 0;
		getchar(); // gets newline char
		printf("\n\n Name: ");
		fgets(user[*i].Name,20, stdin);
		length = strlen(user[*i].Name);
		
		if(length == 1 && user[*i].Name[0] < 65 )
			valid++;
						
	}while(valid == 1);
} 

void 
UserAddress(struct input user[], int *i) // USER ADDRESSS
{
	int valid = 0;
	int length;
	
	do{
		valid = 0;
		printf("\n Address: "); 
		fgets(user[*i].Address,30, stdin);
				
		length = strlen(user[*i].Address);
		
		if(length == 1 && user[*i].Address[0] < 65 )
			valid++;
			
	}while(valid == 1);
}

void 
UserContact(struct input user[], int *i)
{
	int valid = 0; 
	int length; 
	do{
		valid = 0;
		printf("\n Contact: ");
		scanf("%s", user[*i].Contact);
		
		length = strlen(user[*i].Contact);
		
		if(length == 1 && user[*i].Contact[0] < 65 )
			valid++;
		
	}while(valid == 1);
}

int 
SexValid(str10 sex)
{
	int valid = 0;
	if(strcmp(sex, "Female") == 0 || strcmp(sex, "female") == 0)
		valid++;
	else if(strcmp(sex, "Male") == 0 || strcmp(sex, "male") == 0 )
		valid++;
		
	return valid;
}

void 
UserSex(struct input user[], int *i)
{
	do{

		printf("\n Sex: ");
		scanf("%s", user[*i].Sex);
		
		if(SexValid(user[*i].Sex) == 0)
			printf("\n Error: Input cannot be recognized, try again");
		
	}while(SexValid(user[*i].Sex) == 0);	
}

void 
UserFirstDose(struct input user[], int *i)
{
	int valid = 0; 
	int length1, length2, length3;

	do{
		valid = 0;
		printf("\n First Dose (YYYY-MM-DD): ");
		scanf("%s",user[*i].one.dosedate);	
		
		length1 = strlen(user[*i].one.dosedate);
		
		if(length1 == 1 && user[*i].one.dosedate[0] < 65 )
			valid++;
		
	}while(valid == 1);

	do{
		valid = 0;
		printf("\n First Dose Vaccine: ");
		scanf("%s",user[*i].one.Vax);
		
		length2 = strlen(user[*i].one.Vax);
		
		if(length2 == 1 && user[*i].one.Vax[0] < 65 )
			valid++;
		
	}while(valid == 1);

	do{
		valid = 0;
		printf("\n First Dose Vaccine Location: ");
		scanf("%s",user[*i].one.Location);		
		
		length3 = strlen(user[*i].one.Location);
		
		if(length3 == 1 && user[*i].one.Location[0] < 65 )
			valid++;

	}while(valid == 1);	
}

void 
UserSecondDose(struct input user[], int *i)
{
	int valid = 0; 
	int length1, length2, length3;
	
	do{
		valid = 0;
		printf("\n Second Dose (YYYY-MM-DD): ");
		scanf("%s",user[*i].second.dosedate);	
		
		length1 = strlen(user[*i].second.dosedate);
		
		if(length1 == 1 && user[*i].second.dosedate[0] < 65 )
			valid++;
		
	}while(valid == 1);

	valid = 0;
	do{
		valid = 0;
		printf("\n Second Dose Vaccine: ");
		scanf("%s",user[*i].second.Vax);
		
		length2 = strlen(user[*i].second.Vax);
		
		if(length2 == 1 && user[*i].second.Vax[0] < 65 )
			valid++;
		
	}while(valid == 1);

	valid = 0;
	do{
		valid = 0;
		printf("\n Second Dose Vaccine Location: ");
		scanf("%s",user[*i].second.Location);		
		
		length3 = strlen(user[*i].second.Location);
		
		if(length3 == 1 && user[*i].second.Location[0] < 65 )
			valid++;

	}while(valid == 1);
}

void 
UserThirdDose(struct input user[], int *i)
{
		int valid = 0; 
	int length1, length2, length3;
	
	do{
		valid = 0;
		printf("\n Third Dose (YYYY-MM-DD): ");
		scanf("%s",user[*i].third.dosedate);	
		
		length1 = strlen(user[*i].third.dosedate);
		
		if(length1 == 1 && user[*i].third.dosedate[0] < 65 )
			valid++;
		
	}while(valid == 1);

	valid = 0;
	do{
		valid = 0;
		printf("\n Third Dose Vaccine: ");
		scanf("%s",user[*i].third.Vax);
		
		length2 = strlen(user[*i].third.Vax);
		
		if(length2 == 1 && user[*i].third.Vax[0] < 65 )
			valid++;
		
	}while(valid == 1);

	valid = 0;
	do{
		valid = 0;
		printf("\n Third Dose Vaccine Location: ");
		scanf("%s",user[*i].third.Location);		
		
		length3 = strlen(user[*i].third.Location);
		
		if(length3 == 1 && user[*i].third.Location[0] < 65 )
			valid++;

	}while(valid == 1);
}

int 
UniqueAppID(struct input user[], int key)
{
	int i, notUnique = 0;
	for(i=0; i < MAX; i++)
	{
		if(user[i].user1.appID == key && (user[i].user1.appID == 1001 || user[i].user1.appID == 1002))
			notUnique++;
	}
	return notUnique;
}

int 
AppID(struct input user[], int *i)  	
{
	do{
		printf("\n AppID: ");
		scanf("%d", &user[*i].user1.appID);
		
		if(UniqueAppID(user,user[*i].user1.appID) != 0 || IDValidity(user[*i].user1.appID) == 0)
			printf("\n Error: appID already exist, try again.");
			
	}while(UniqueAppID(user,user[*i].user1.appID) != 0 || IDValidity(user[*i].user1.appID) == 0);
	return user[*i].user1.appID;
	
}


void 
SampleAppointment()
{
	printf("\n AppID:..............................1001");
	printf("\n Name:...............................Juan Dela Cruz");
	printf("\n Location:...........................Manila ");
	printf("\n Vaccine:............................Pfizer");
	printf("\n Date (YYYY-MM-DD):..................2023-02-16\n");
	printf("\n Time (24-hour format):..............14:00");
	printf("\n Dose Type (First/Second/Third):.....First");
	printf("\n Dose (YYYY-MM-DD):..................2023-02-16\n\n");
}

void 
ApplicationName(struct input user[], int *i)  	// APPLICATION NAME 
{
	int valid = 0;
	int length; 
	do{
		valid = 0;
		getchar(); // get newline
		printf("\n Name: ");
		fgets(user[*i].user1.Name,20, stdin);
		
		length = strlen(user[*i].user1.Name);
		if(length == 1 && user[*i].user1.Name[0] < 65)
			valid++;
			
	}while(valid == 1);

}

void 
ApplicationLocation(struct input user[], int *i) 	// LOCATION
{
	int valid = 0;
	int length; 
	
	do{
		valid = 0;
		printf("\n Location: "); 
		fgets(user[*i].user1.Location, 10, stdin);
		
		length = strlen(user[*i].user1.Location);
		if(length == 1 && user[*i].user1.Location[0] < 65)
			valid++;
			
	}while(valid == 1);
}

void 
ApplicationVaccine(struct input user[], int *i)	// VACCINE
{
	int valid = 0;
	int length; 
	
	do{
		valid = 0;
		printf("\n Vaccine: "); 
		fgets(user[*i].user1.Vax, 10, stdin);
		
		length = strlen(user[*i].user1.Vax);
		if(length == 1 && user[*i].user1.Vax[0] < 65)
			valid++;
	}while(valid == 1);
}

void 
ApplicationDate(struct input user[], int *i)
{
	int valid = 0;
	int length; 
	
	do{
		valid = 0;
		printf("\n Date (YYYY-MM-DD): ");
		fgets(user[*i].user1.Date,11, stdin);
		
		length = strlen(user[*i].user1.Date);
		if(length == 1 && user[*i].user1.Date[0] < 65)
			valid++;
		
	}while(valid == 1);
}

 void 
 ApplicationTime(struct input user[], int *i)
{ 
	int valid = 0;
	int length; 

	do{
		valid = 0;
		printf("\n Time (24-hour format): ");
		fgets(user[*i].user1.time,11, stdin);
		
		length = strlen(user[*i].user1.time);
		if(length == 1 && user[*i].user1.time[0] < 65)
			valid++;
			
	}while(valid == 1);	
}

void 
ApplicationType(struct input user[], int *i)
{
	int valid = 0;
	int length; 
	
	do{
		valid = 0;
		printf("\n Dose Type (First/Second/Third): ");
		fgets(user[*i].user1.type,11, stdin);
		
		length = strlen(user[*i].user1.type);
		if(length == 1 && user[*i].user1.type[0] < 65)
			valid++;
		
	}while(valid == 1);
	
}
void 
ApplicationDose(struct input user[], int *i)
{
	int valid = 0;
	int length; 
	
	do{
		valid = 0;
		printf("\n Dose (YYYY-MM-DD): ");
		fgets(user[*i].user1.dose,11, stdin);
		
		length = strlen(user[*i].user1.dose);
		if(length == 1 &&user[*i].user1.dose[0] < 65)
			valid++;
		
	}while(valid == 1);

}

/*
	PINAGSAMA NA ANO FUNCTION FOR INPUT 
*/

void 
USER_REGISTRATION(struct input user[], int *i)
{
	UserID(user, i);
	UserPassword(user, i);
	UserName(user, i);
	UserAddress(user, i);
	UserContact(user, i);
	UserSex(user, i);
	printf("\n == FIRST DOSE ==");
	printf("\n Note: if you have not received any booster type N/A\n");
	UserFirstDose(user, i);
	printf("\n == SECOND DOSE ==");
	printf("\n Note: if you have not received any booster type N/A\n");
	UserSecondDose(user, i);
	printf("\n == THIRD DOSE ==");
	printf("\n Note: if you have not received any booster type N/A\n");
	UserThirdDose(user, i);
	printf("\n Success: User registration completed\n");
	user[*i].user1.deleted_application = 1;
}

void 
USER_APPOINTMENT(struct input user[], int *i)
{
	
	printf("\n == REGISTER APPOINTMENT HERE ==\n");
	AppID(user, i);  	
	ApplicationName(user, i); 
	ApplicationLocation(user, i);
	ApplicationVaccine(user, i);
	ApplicationDate(user, i);
	ApplicationTime(user, i);
	ApplicationType(user, i);
	ApplicationDose(user, i);
	printf("\n Success: Appointment Registration completed\n");	
}

void 
VACCIBOT(str100 questions[], str100 answer[], int n)/////////////////////////////////////////999999999999999999999999999999999999999999999999999999999999999
{
	int i;
	int found = 0;
	str100 quest;
	int loop = 1;
	printf("\n == WELCOME TO VACCIBOT ==\n\n");
	printf("\n Note: Vaccibot aims to answer all related COVID-19 questions the user has\n");
	printf("\n Vaccibot: Hi! This is Vaccibot, how may I help you?\n");
	while(loop == 1)
	{
		found = 0;
		printf("\n\n Ask here: ");
		getchar();
		scanf("%[^\n]",quest);
		
		for(i = 0; i < n && found == 0; i++)
		{
			if(strcmp(questions[i], quest) == 0)
                found++;	
		}	
                
        if(found != 0)
        {
        	sleep(1);
        	printf("\n Vaccibot: %s", answer[i-1]);	
		}
		
        else 
        {
        	sleep(1);
        	printf("\n Vaccibot: Sorry, I am not familiar with your question, try again\n");
		}
			sleep(1);
			printf("\n\n Vaccibot: if I answered all your questions, press 0 to exit");
			sleep(1);
			printf("\n\n Vaccibot: if you have more questions, press 1 to continue");
			sleep(1);
			printf("\n\n Enter key: ");
        	scanf("%d", &loop);
	}
	
}
/*
	edit cancel add user view reg and appointment  and chatbot


*/

void 
DeleteUser(struct input user[], int i)
{
	user[i].UserID = 0;	
	user[i].deleted_user = 1;  
	printf("\n Success: User Registration deleted\n"); 

}

void 
EditUser(struct input user[], int *i)
{
	int option;
	printf("\n == EDIT USER REGISTRATION ==\n\n");
	
	do{
		printf("\n Choose among the following to edit");
		printf("\n [0] Exit");
		printf("\n [1] UserID");
		printf("\n [2] UserPassword");
		printf("\n [3] UserName");
		printf("\n [4] UserAddress");
		printf("\n [5] UserContact");
		printf("\n [6] UserSex ");
		printf("\n [7] UserFirstDose");
		printf("\n [8] UserSecondDose");
		printf("\n [9] UserThirdDose");
		printf("\n This will officially alter your information");
		printf("\n\n Enter an option: ");
		scanf("%d", &option);
		
		switch(option)
		{
			case 0: //exit
				break;
			case 1: 
				UserID(user, i);
				printf("\n Success: UserID edited \n");
				break;
			case 2:
				UserPassword(user, i);
				printf("\n Success: Password edited \n");
				break;
			case 3:	
				UserName(user, i);
				printf("\n Success: Name edited \n");
				break;
			case 4: 
				UserAddress(user, i);
				printf("\n Success: Address edited \n");
				break;
			case 5: 
				UserContact(user, i);
				printf("\n Success: Contact edited \n");
				break;
			case 6:
				UserSex(user, i);
				printf("\n Success: Sex edited \n");
				break;
			case 7: 
				UserFirstDose(user, i);
				printf("\n Success: First dose edited \n");
				break;
			case 8:
				UserSecondDose(user, i);
				printf("\n Success: Second dose edited \n");
				break;
			case 9:
				UserThirdDose(user, i);
				printf("\n Success: Third dose edited \n");
				break;			
				
		}
	}while(option != 0 && option <= 9);
	
}

//APPOINTMENT
void 
CancelAppointment(struct input user[], int i)
{	
		user[i].user1.appID = 0;
		user[i].user1.deleted_application = 1; 	
		printf("\n Success: Appointment is deleted\n");		
}

void 
AddAppointment(struct input user[], int *i, int ID, int app_index)												
{	
		AppID(user,i);  	
		ApplicationName(user,i); 
		ApplicationLocation(user,i);
		ApplicationVaccine(user,i);
		ApplicationDate(user,i);
		ApplicationTime(user,i);
		ApplicationType(user, i);
		ApplicationDose(user,i);
		user[ID].user1.deleted_application = 0;
		app_index++;	
}

void 
EditAppointment(struct input user[], int *i, int dm_app)
{	
	int option;
	printf("\n== EDIT USER APPOINTMENT ==\n\n");
	
	do{
		printf("\n Choose among the following to edit");
		printf("\n [0] Exit");
		printf("\n [1] AppID");
		printf("\n [2] Name");
		printf("\n [3] Location");
		printf("\n [4] Vaccine");
		printf("\n [5] Date");
		printf("\n [6] Time");
		printf("\n [7] Dose Type");
		printf("\n [8] Dose");
		printf("\n Warning: This will officially alter your application");
		printf("\n Note: Enter 0 to exit ");
		printf("\n\n Enter an option: ");
		scanf("%d", &option);
		
		switch(option)
		{
			case 0:
				break;
			case 1: 
				AppID(user, i);
				printf("\n Success: AppID edited");
				break;
			case 2:
				ApplicationName(user, i);
				printf("\n Success: Name edited");
				break;
			case 3:	
				ApplicationLocation(user, i);
				printf("\n Success: Location edited");
				break;
			case 4: 
				ApplicationVaccine(user, i);
				printf("\n Success: Vaccine edited");
				break;
			case 5: 
				ApplicationDate(user, i);
				printf("\n Success: Date edited");
				break;
			case 6:
				ApplicationTime(user, i);
				printf("\n Success: Time edited");
				break;
			case 7:
				ApplicationType(user, i);
				printf("\n Success: Dose Type edited");
				break;
			case 8: 
				ApplicationDose(user, i);
				printf("\n Success: Dose edited");
				break;
				
		}
	}while(option != 0 && option <= 8);
}


// CHATBOT
int 
ChatbotIndex(int key)
{
    int i = 0;
    
    for(i = 0; i < QUESTION; i++)
        if(key == i)
            return i;
    
    return -1;
}

int 
CancelChatbot(str100 question[], str100 answers[], int k)
{
	int i;
    int del;
    int loop;

	printf("\n== DELETE USER REGISTRATION ==\n\n");
    do{
    	printf("\n Warning: This will permanently delete a chatbot set\n");
        
		printf("\n Enter Chatbot number: ");
        scanf("%d", &del);
        del = ChatbotIndex(del);

        if(del == -1)
        {
        	printf("\n Error: Chatbot set does not exist\n");
        }
        else
            {
            	for(i = del; i < k; i++)
            	{
                strcpy(question[i], question[i+1]);
                strcpy(answers[i], answers[i+1]);
                printf("\n Success: Chatbot set deleted");
	            }
	            k--;
			}
			
		printf("\n Press 0 - To Exit");
		printf("\n Press 1 - To Delete Chatbot set: ");
		scanf("%d", &loop);

    }while(loop == 1);
    
    return k;	
}

int 
AddChatbot(str100 question[], str100 answers[], int i)
{
	int loop;
    str100 quest;
    str100 ans;

    do{
		printf("\n Warning: This will add a chatbot set\n");
		printf("\n New Question: ");
		scanf("%[^\n]", quest);
        strcpy(question[i], quest);
        printf("\n New Answer: ");
        scanf("%[^\n]", ans);
        strcpy(answers[i], ans);
        printf("\n Success: Chatbot set added");
        i++;
        
        printf("\n Press 0 - To Exit");
		printf("\n Press 1 - To Add a Chatbot set: ");
		scanf("%d", &loop);
      
    }while(loop == 1);

    return i;
}

void 
EditChatbot(str100 question[], str100 answers[], int k)
{
    int loop;
	int edit;
    do{
       
	    printf("\n Enter Chatbot number:   ");
        scanf("%d", &edit);

        edit = ChatbotIndex(edit);

        if(edit == -1)
        {
        	printf("\n Error: Question and answer does not exist");
        }
        else
    	{
            printf("\n Edit Question: ");
            scanf("%[^\n]", question[edit]);
            printf("\n Edit Answer:   ");
            scanf("%[^\n]", answers[edit]);
        
            printf("\n Success: Chatbot set edited");
		}

        printf("\n Press 0 - To Exit");
		printf("\n Press 1 - To Add a Chatbot set: ");
		scanf("%d", &loop);

    }while(loop == 1);
	
}

/*
		VIEW APP REG CHATBOT

*/
void 
ViewUser(struct input user[], int n)
{
	int i;
	printf("\n== VIEW USER REGISTRATION ==\n\n");	
	
	for(i = 0; i < n; i++)
	{
		printf("\n User Registration %d", i);
		printf("\n UserID:.....%d", user[i].UserID);
		printf("\n Password:...%s", user[i].Pw);
		printf("\n Name:.......%s", user[i].Name);
		printf("\n Address:....%s", user[i].Address);
		printf("\n Contact:....%s", user[i].Contact);
		printf("\n Sex:........%s", user[i].Sex);
		printf("\n First Dose: ");
		printf("\n Dose:.......%s", user[i].one.dosedate);
		printf("\n Vaccine:....%s", user[i].one.Vax);
		printf("\n Location:...%s", user[i].one.Location);
		printf("\n Second Dose: ");
		printf("\n Dose:.......%s", user[i].second.dosedate);
		printf("\n Vaccine:....%s", user[i].second.Vax);
		printf("\n Location:...%s", user[i].second.Location);
		printf("\n Third Dose: ");
		printf("\n Dose:.......%s", user[i].third.dosedate);
		printf("\n Vaccine:....%s", user[i].third.Vax);
		printf("\n Location:...%s", user[i].third.Location);
		printf("\n");
	}	
}

void 
ViewAppointment(struct input user[], int n)
{

	int i;
	printf("\n== VIEW APPOINTMENT ==\n\n");	
	
	for(i = 0; i < n; i++)
	{
		printf("\n Appointment %d", i);
		printf("\n AppID:........%d", user[i].user1.appID);
		printf("\n Name:.........%s", user[i].user1.Name);
		printf("\n Location:.....%s", user[i].user1.Location);
		printf("\n Vaccine:......%s", user[i].user1.Vax);
		printf("\n Date:.........%s", user[i].user1.Date);
		printf("\n Time:.........%s", user[i].user1.time);
		printf("\n Dose Type:....%s", user[i].user1.type);
		printf("\n Dose:.........%s", user[i].user1.dose);
		printf("\n");
	}	

}

void ViewChatbot(str100 question[], str100 answers[], int n)
{
	int i;
	printf("\n== VIEW APPOINTMENT ==\n\n");	
	
	for(i = 0; i < n; i++)
	{
		printf("\n Chatbot set %d", i);
		printf("\n Question:..%s", question[i]);
		if(i != QUESTION-1)
			printf("\n");
	}	
}


/*
	
	MANAGE APPOINTMENT 

*/ 

void 
ManageAppointment(struct input user[], int *i, int vaxmenu, int dm_app)
{
	int option;
	printf("\n== MANAGE YOUR APPOINTMENT ==\n\n");
	
	do{
		printf("\n[1] Cancel Appointment");
		printf("\n[2] Alter Appointment Information");
		printf("\n[3] Return to Vaccination Appointment");
		printf("\n\nEnter an option: ");
		scanf("%d", &option);
		switch(option)
		{
			case 1:
				 CancelAppointment(user, *i);
				break;
			case 2:
				 EditAppointment(user, i, dm_app);
				break;
			
			case 3:
				VaccineRegMenu();
				Switching(&vaxmenu);
				break;
		
		}
	}while(option >= 1 || option <=3 );
}

/*

			LOG IN MENUS
*/
int
SearchUserID(int key, int n, struct input user[])
{
    int i = 0;
    
    for(i = 0; i < n; i++)
        if(user[i].UserID == key)
            return i;
    return -1;
}

int /////////////////////////////////////////////////////////////////////////////////////////////////////////////
SearchAppID(int key, int n, struct input user[])
{
    int i = 0;
    
    for(i = 0; i < n; i++)
        if(user[i].user1.appID == key)
            return i;
    return -1;
}

int 
UserRegister(struct input user[], int i)
{
	int Userlogin;
	str10 UserPassword;
	int ctr = 0;
	int attempt = 0;

	while(attempt < 3 && ctr == 0)
	{
		printf("\n Enter UserID: ");
		scanf("%d", &Userlogin);
		Password(UserPassword);
		
		i = SearchUserID(Userlogin, i, user);
		if(strcmp(UserPassword, user[i].Pw) == 0)
		{
			ctr = 1;
			printf("\n === Log in successful ===\n\n");     
		}
		else
		{
			printf("\n Error: Password does not match the system, try again.\n\n");
			attempt++;
		}
	}	
		if(ctr == 1)
			return i;
		else 
			return -1;
}
int 
AdminLogIn(struct admin admin1)
{
	int ctr = 0; 
	int success = 0; // inadd ko toh
	int attempt = 0;
	int AdminID;
	str10 AdminPW;
	
	while(attempt < 3 && success == 0)
	{
		printf("\n Admin ID: ");
		scanf("%d", &AdminID);
		Password(AdminPW);
		
		if(AdminID == admin1.ID)
		{
			if(strcmp(AdminPW, admin1.PW) == 0)
			{
				printf("\n === Login Successful ===\n\n");
				ctr = 1;
				success = 1;
				attempt = 3;
			}
			else
			{
				printf("\n Error: Password Incorrect\n");
				attempt++;
			}
		}
		
		if(AdminID != admin1.ID) 
			{
				printf("\n Error: UserID does not match the system\n");
				attempt++;
			}
		
		if(attempt == 3 && success == 0)
		{
			printf("\n Error: You have used up your attempts, program will now be terminated\n\n");
			return ctr;
		}
	}
	return ctr;
}


/*
		IMPORT FILES

*/

int 
ImportUser(struct input user[], FILE *import_file, int i )
{
	str30 import;
	str100 temp;
	int king;

	fprintf(stdout, "\n Enter Import File: "); 
	fscanf(stdin, "%s", import);
	
	if((import_file = fopen(import, "r")) == NULL)
			fprintf(stderr, "\n Error: %s file does not exist", import);	
	else
		fprintf(stdout,"\n %s loaded successfully\n\n",import);
	
	while(!feof(import_file))
	{
		fscanf(import_file, "%d", &user[i].UserID);
		fscanf(import_file, "%s", user[i].Pw );
		fgets(temp, sizeof(str100), import_file);
		fscanf(import_file, "%[^\n]",user[i].Name);
		fgets(temp, sizeof(str100), import_file);
		fscanf(import_file, "%[^\n]",user[i].Address);
		fscanf(import_file, "%s",user[i].Contact);
		fscanf(import_file, "%s",user[i].Sex);
		fscanf(import_file, "%s %s %s", user[i].one.Location, user[i].one.dosedate, user[i].one.Vax);
		fscanf(import_file, "%s %s %s", user[i].second.Location, user[i].second.dosedate, user[i].second.Vax);
		fscanf(import_file, "%s %s %s", user[i].third.Location, user[i].third.dosedate, user[i].third.Vax  );
		user[i].user1.deleted_application = 1;
		
		if(UniqueID(user,user[i].UserID) != 1)  
		{
			printf("\n == USER REGISTRATION ==\n\n");
			printf("\n UserID:...%d ", user[i].UserID);
			printf("\n Password:.%s",user[i].Pw );
			printf("\n Name:.....%s",user[i].Name);
			printf("\n Address:..%s",user[i].Address);
			printf("\n Contact:..%s",user[i].Contact);
			printf("\n Sex:......%s",user[i].Sex);
			printf("\n\n== FIRST DOSE INFORMATION==\n\n");
			printf("\n First Dose:....%s", user[i].one.dosedate);
			printf("\n Dose Vaccine:..%s", user[i].one.Vax);
			printf("\n Location:......%s", user[i].one.Location);
			printf("\n\n== SECOND DOSE INFORMATION==\n\n");
			printf("\n Second Dose:...%s", user[i].second.dosedate);
			printf("\n Dose Vaccine:..%s", user[i].second.Vax);
			printf("\n Location:......%s", user[i].second.Location);
			printf("\n\n== THIRD DOSE INFORMATION==\n\n");
			printf("\n Third Dose:....%s", user[i].third.dosedate);
			printf("\n Dose Vaccine:..%s", user[i].third.Vax);
			printf("\n Location:......%s", user[i].third.Location);
			
			printf("\n Press 1 - Import the record");
			printf("\n Press 0 - Data will not be recorded");
			printf("\n Enter key: ");
			scanf("%d", &king);
			
			if(king == 1 )
				i++;
	}	
}
fclose(import_file);
	return i; 
}

int 
Import_Appointment(struct input user[], FILE *import_file, int *i, int user_index)
{
	int king;
	int num = 0;
	int ID, ID2;
	str30 import;
	str100 temp;
	fprintf(stdout, "\n Enter Import File: "); 
	fscanf(stdin, "%s", import);
	
	if((import_file = fopen(import, "r")) == NULL)
			fprintf(stderr, "\n Error: %s file does not exist", import);	
	else
		fprintf(stdout,"\n %s loaded successfully\n\n",import);
		
	while(!feof(import_file))
	{
		fscanf(import_file, "%d", &ID);
		fscanf(import_file, "%d", &ID2);
		num = SearchUserID(ID2, user_index, user);
		user[num].user1.appID = ID;
		fgets(temp, sizeof(str30), import_file);
		fscanf(import_file, "%[^\n]",user[num].user1.Name);
		fscanf(import_file, "%s",user[num].user1.Location);
		fscanf(import_file, "%s",user[num].user1.Vax);
		fscanf(import_file,"%s",user[num].user1.Date);
		fscanf(import_file, "%s", user[num].user1.time);
		fscanf(import_file, "%s", user[num].user1.type);
		fscanf(import_file, "%s", user[num].user1.dose);
		user[num].user1.deleted_application = 0;
		
	
			printf("\n\n == APPOINTMENT REGISTRATION ==\n\n");
			printf("\n AppID:.......%d",user[num].user1.appID);
			printf("\n Name:........%s",user[num].user1.Name);
			printf("\n Location:....%s",user[num].user1.Location);
			printf("\n Vaccine:.....%s",user[num].user1.Vax);
			printf("\n Date:........%s",user[num].user1.Date);
			printf("\n Time:........%s",user[num].user1.time);
			printf("\n Dose Type:...%s",user[num].user1.type);
			printf("\n Dose:........%s",user[num].user1.dose);
			
			printf("\n Press 1 - Import the record");
			printf("\n Press 0 - Data will not be recorded");
			printf("\n Enter key: ");
			scanf("%d", &king);
			if(king == 1 )
				*i += 1;
	}
	fclose(import_file);
	return *i;	
}

int 
import_Questions(FILE *question_file, str100 questions[], str100 answers[], int i)   
{
	int king;
	str30 import;
	str100 temp;
	fprintf(stdout, "\n Enter Import File: "); 
	fscanf(stdin, "%s", import);
	
	if((question_file = fopen(import, "r")) == NULL)
			fprintf(stderr, "\n Error: %s file does not exist", import);	
	else
		fprintf(stdout,"\n %s loaded successfully\n\n",import);
	
	while(!feof(question_file))
	{
		fscanf(question_file,"%[^\n]",questions[i]);
		fgets(temp, sizeof(str100), question_file);
		fscanf(question_file,"%[^\n]",answers[i]);
		fgets(temp, sizeof(str100), question_file);
		
		printf("\n Question: %s",questions[i]);
		printf("\n Answer: %s",answers[i]);	
		
		printf("\n Press 1 - Import the record");
		printf("\n Press 0 - Data will not be recorded");
		printf("\n Enter key: ");
		scanf("%d", &king);
		
		if(king == 1 )
			i++;	
	}
	fclose(question_file);
	return i;	
}

/*
		EXPORT FILES

*/

void Append_User(struct input user[], FILE *import_file, int n)
{
	str30 import;
	int i;
	strcpy(import, " ");
		
	if((import_file = fopen("Users_export.txt", "w")) == NULL)
	{
		fprintf(stderr, "\n Error: Users.txt file does not exist");	
	}
	else 
	{
		for(i=0;i< n; i++)
		{
			if(user[i].deleted_user != 1 && strcmp(user[i].Name," ") !=0 )
			{
				fprintf(import_file, "%d %s\n", user[i].UserID, user[i].Pw );
				fprintf(import_file, "%s\n",user[i].Name);
				fprintf(import_file, "%s\n",user[i].Address);
				fprintf(import_file, "%s\n",user[i].Contact);
				fprintf(import_file, "%s\n",user[i].Sex);
				fprintf(import_file, "%s %s %s\n", user[i].one.Location, user[i].one.dosedate, user[i].one.Vax);
				fprintf(import_file, "%s %s %s\n", user[i].second.Location, user[i].second.dosedate, user[i].second.Vax);
				fprintf(import_file, "%s %s %s\n", user[i].third.Location, user[i].third.dosedate, user[i].third.Vax  );
				
				if(i != n-1)
					fprintf(import_file, "\n");
			}
		}
		
	}
	
}
void Append_App(struct input user[], FILE *export_file, int n)
{	
	int i;
		
	if((export_file = fopen("Appointment_export.txt", "w")) == NULL)
	{
		fprintf(stderr, "\n Error: Appointment.txt file does not exist");	
	}
	else 
	{
		for(i=0;i< n; i++)
		{
			if(user[i].user1.deleted_application != 1)
			{
				fprintf(export_file, "%d %d\n", user[i].user1.appID, user[i].UserID);
	            fprintf(export_file, "%s\n", user[i].user1.Name);
	            fprintf(export_file, "%s\n", user[i].user1.Location);
	            fprintf(export_file, "%s\n", user[i].user1.Vax);
	            fprintf(export_file, "%s\n", user[i].user1.Date);
	            fprintf(export_file, "%s\n", user[i].user1.time);
	            fprintf(export_file, "%s\n", user[i].user1.type);
	            fprintf(export_file, "%s\n", user[i].user1.dose);
			
				if(i != n-1)
					fprintf(export_file, "\n");
			}
		}
		
	}
	fclose(export_file);
	
}
void Append_Chat(str100 questions[], str100 answer[], FILE *export_file, int n, struct input user[])
{
	int i;
		
	if((export_file = fopen("Chatbot_export.txt", "w")) == NULL)
	{
		fprintf(stderr, "\n Error: Chatbot.txt file does not exist");	
	}
	else 
	{
		for(i=0;i< n; i++)
		{
			if(user[i].deleted_user != 1 && strcmp(user[i].Name," ") !=0 )
			{
				fprintf(export_file, "%s\n", questions[i]);
			    fprintf(export_file, "%s\n", answer[i]);
			        
			    if(i != n-1)
			            fprintf(export_file, "\n\n");
			}
		}
		
	}
	fclose(export_file);
}

int
Export_All(struct input user[], FILE *export_file)
{
    
    str30 exportfile;
    printf("\n Enter Export File: ");
    scanf("%s", exportfile);
    
   	if((export_file = fopen(exportfile, "r"), exportfile) == NULL)
		fprintf(stderr, "\nError: %s file does not exist", exportfile);	
	else  
	{	
		if(strcmp(exportfile,"Users.txt")== 0)
			return 1;
		else if(strcmp(exportfile,"Appointment.txt")== 0)
			return 2;
		else if(strcmp(exportfile,"Chatbot.txt")== 0)
			return 3;
	}
 		return -1;
    	fclose(export_file);		
	}  

int 
Terminated_Program()
{
	printf("\n Warning: All data has been exported");
	sleep(1);
	printf("\n Warning: All user information, Appoinments, and Chatbot data will now be erased from the program");
	sleep(1);
	printf("\n === The program will now be Terminated ===");
	return 0;	
}
