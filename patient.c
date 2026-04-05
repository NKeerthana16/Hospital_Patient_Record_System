#include <stdio.h>
#include <string.h>

#define MAX 100

struct patient
{
    int id;
    char name[50];
    int age;
    char gender[10];
    char disease[50];
    char doctor[50];
    char admissionDate[20];
    char contact[20];

    char attenderName[50];
    int attenderAge;
    char attenderContact[20];
};

struct patient p[MAX];
int count = 0;

/* Used to generate unique patient IDs automatically */
int nextID = 101;


/* Clears leftover input from buffer when invalid data is entered */
void clearBuffer()
{
    while(getchar()!='\n');
}


/* Validates phone number (must contain exactly 10 digits) */
int validPhone(char phone[])
{
    int i;

    if(strlen(phone)!=10)
        return 0;

    for(i=0;i<10;i++)
    {
        if(phone[i]<'0' || phone[i]>'9')
            return 0;
    }

    return 1;
}


/* Adds a new patient record with validations */
void addPatient()
{
    char choice;

    if(count>=MAX)
    {
        printf("Hospital capacity full!\n");
        return;
    }

    printf("\n+--------------------------------------+\n");
    printf("|           ADD PATIENT RECORD         |\n");
    printf("+--------------------------------------+\n");

    /* Auto generated patient ID */
    p[count].id = nextID;
        printf("Patient ID              : %d\n",p[count].id);
    nextID++;

    printf("Enter Name              : ");
    scanf(" %[^\n]",p[count].name);

    /* Age validation */
    do
    {
        printf("Enter Age               : ");

        if(scanf("%d",&p[count].age)!=1)
        {
            printf("Invalid input!\n");
            clearBuffer();
            p[count].age=-1;
            continue;
        }

        if(p[count].age<=0 || p[count].age>120)
            printf("Invalid Age!\n");

    }while(p[count].age<=0 || p[count].age>120);

    printf("Enter Gender            : ");
    scanf("%s",p[count].gender);

    printf("Enter Disease           : ");
    scanf(" %[^\n]",p[count].disease);

    printf("Enter Doctor Assigned   : ");
    scanf(" %[^\n]",p[count].doctor);

    printf("Enter Admission Date    : ");
    scanf("%s",p[count].admissionDate);

    /* Patient contact validation */
    do
    {
        printf("Enter Contact Number    : ");
        scanf("%s",p[count].contact);

        if(!validPhone(p[count].contact))
            printf("Invalid phone number!\n");

    }while(!validPhone(p[count].contact));

    printf("Is there any Attender? (y/n): ");
    scanf(" %c",&choice);

    if(choice=='y' || choice=='Y')
    {
        printf("Enter Attender Name     : ");
        scanf(" %[^\n]",p[count].attenderName);

        /* Attender age validation */
        do
        {
            printf("Enter Attender Age      : ");

            if(scanf("%d",&p[count].attenderAge)!=1)
            {
                printf("Invalid input!\n");
                clearBuffer();
                p[count].attenderAge=-1;
                continue;
            }

            if(p[count].attenderAge<=0 || p[count].attenderAge>120)
                printf("Invalid Attender Age!\n");

        }while(p[count].attenderAge<=0 || p[count].attenderAge>120);

        do
        {
            printf("Enter Attender Contact  : ");
            scanf("%s",p[count].attenderContact);

            if(!validPhone(p[count].attenderContact))
                printf("Invalid phone number!\n");

        }while(!validPhone(p[count].attenderContact));
    }
    else
    {
        strcpy(p[count].attenderName,"No");
        p[count].attenderAge=0;
        strcpy(p[count].attenderContact,"No");
    }

    count++;

    printf("\nPatient Record Added Successfully!\n");
}


/* Displays all patient records in table format */
void displayPatients()
{
    int i;

    if(count==0)
    {
        printf("\nNo patient records found.\n");
        return;
    }

   printf("\n+------+----------------+-----+--------+------------+------------+--------------+--------------+\n");
    printf("| ID   | Name           | Age | Gender | Disease    | Doctor     | Contact      | Attender     |\n");
    printf("+------+----------------+-----+--------+------------+------------+--------------+--------------+\n");

    for(i=0;i<count;i++)
    {
        printf("| %-4d | %-14s | %-3d | %-6s | %-10s | %-10s | %-12s | %-12s |\n",
        p[i].id,
        p[i].name,
        p[i].age,
        p[i].gender,
        p[i].disease,
        p[i].doctor,
        p[i].contact,
        p[i].attenderName);
    }

    printf("+------+----------------+-----+--------+------------+------------+--------------+--------------+\n");
}


/* Displays complete details of a single patient using ID */
void displaySinglePatient()
{
    int id,i,found=0;

    printf("\nEnter Patient ID : ");
    scanf("%d",&id);

    for(i=0;i<count;i++)
    {
        if(p[i].id==id)
        {
            printf("\n+--------------------------------------+\n");
            printf("|            PATIENT DETAILS           |\n");
            printf("+--------------------------------------+\n");

            printf("| ID               : %-16d |\n",p[i].id);
            printf("| Name             : %-16s |\n",p[i].name);
            printf("| Age              : %-16d |\n",p[i].age);
            printf("| Gender           : %-16s |\n",p[i].gender);
            printf("| Disease          : %-16s |\n",p[i].disease);
            printf("| Doctor           : %-16s |\n",p[i].doctor);
            printf("| Admission Date   : %-16s |\n",p[i].admissionDate);
            printf("| Contact          : %-16s |\n",p[i].contact);
            printf("| Attender Name    : %-16s |\n",p[i].attenderName);
            printf("| Attender Age     : %-16d |\n",p[i].attenderAge);
            printf("| Attender Contact : %-16s |\n",p[i].attenderContact);

            printf("+--------------------------------------+\n");

            found=1;
            break;
        }
    }

    if(found==0)
        printf("Patient not found.\n");
}


/* Search menu allowing search by multiple attributes */
void searchPatient()
{
    int choice,i,age,id,found=0;
    char name[50],disease[50];

    printf("\n1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("3. Search by Age\n");
    printf("4. Search by Disease\n");
    printf("Enter choice: ");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
        printf("Enter Patient ID: ");
        scanf("%d",&id);

        for(i=0;i<count;i++)
        {
            if(p[i].id==id)
            {
                printf("Name: %s  Disease: %s\n",p[i].name,p[i].disease);
                found=1;
            }
        }
        break;

        case 2:
        printf("Enter Name: ");
        scanf(" %[^\n]",name);

        for(i=0;i<count;i++)
        {
            if(strcmp(p[i].name,name)==0)
            {
                printf("ID:%d  Disease:%s\n",p[i].id,p[i].disease);
                found=1;
            }
        }
        break;

        case 3:
        printf("Enter Age: ");
        scanf("%d",&age);

        for(i=0;i<count;i++)
        {
            if(p[i].age==age)
            {
                printf("ID:%d Name:%s\n",p[i].id,p[i].name);
                found=1;
            }
        }
        break;

        case 4:
        printf("Enter Disease: ");
        scanf(" %[^\n]",disease);

        for(i=0;i<count;i++)
        {
            if(strcmp(p[i].disease,disease)==0)
            {
                printf("ID:%d Name:%s\n",p[i].id,p[i].name);
                found=1;
            }
        }
        break;
    }

    if(!found)
        printf("No matching records found.\n");
}


/* Update limited fields instead of full record */
void updatePatient()
{
    int id,i,choice;

    printf("\nEnter Patient ID to update: ");
    scanf("%d",&id);

    for(i=0;i<count;i++)
    {
        if(p[i].id==id)
        {
            printf("\n1. Update Disease & Doctor\n");
            printf("2. Update Contact Number\n");
            printf("Enter choice: ");
            scanf("%d",&choice);

            if(choice==1)
            {
                printf("Enter New Disease : ");
                scanf(" %[^\n]",p[i].disease);

                printf("Enter New Doctor : ");
                scanf(" %[^\n]",p[i].doctor);
            }
            else if(choice==2)
            {
                do
                {
                    printf("Enter New Contact Number : ");
                    scanf("%s",p[i].contact);

                }while(!validPhone(p[i].contact));
            }

            printf("Record Updated.\n");
            return;
        }
    }

    printf("Patient not found.\n");
}


/* Removes a patient record and shifts remaining records */
void deletePatient()
{
    int id,i,j;

    printf("\nEnter Patient ID to delete: ");
    scanf("%d",&id);

    for(i=0;i<count;i++)
    {
        if(p[i].id==id)
        {
            for(j=i;j<count-1;j++)
                p[j]=p[j+1];

            count--;
            printf("Patient Record Deleted.\n");
            return;
        }
    }

    printf("Patient not found.\n");
}


/* Displays total number of stored patients */
void countPatients()
{
    printf("\nTotal Patients : %d\n",count);
}


/* Main control loop with menu driven interface */
int main()
{
    int choice;

    while(1)
    {
        printf("\n+------------------------------------------+\n");
        printf("|      HOSPITAL PATIENT RECORD SYSTEM      |\n");
        printf("+------------------------------------------+\n");
        printf("| 1. Add Patient                           |\n");
        printf("| 2. Display All Patients                  |\n");
        printf("| 3. Display Single Patient                |\n");
        printf("| 4. Search Patient                        |\n");
        printf("| 5. Update Patient                        |\n");
        printf("| 6. Delete Patient                        |\n");
        printf("| 7. Count Patients                        |\n");
        printf("| 8. Exit                                  |\n");
        printf("+------------------------------------------+\n");

        printf("Enter your choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1: addPatient(); break;
            case 2: displayPatients(); break;
            case 3: displaySinglePatient(); break;
            case 4: searchPatient(); break;
            case 5: updatePatient(); break;
            case 6: deletePatient(); break;
            case 7: countPatients(); break;
            case 8: printf("Exiting...");return 0;
            default: printf("Invalid Choice\n");
        }
    }
}