#pragma warning(disable : 4996)

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <windows.h>
#include <ctype.h>

FILE *ITfp = NULL;
FILE *Personfp = NULL;
FILE *Settingsfp = NULL;

static int lastITUser = 0;
static int lastPatient = 0;
int exit_ = 1;
// int settings.age_limit = 20;
// int settings.vaccine_capcity = 70;
int vaccine_remained = 70;
struct Person
{
    char first_name[50];
    char last_name[50];
    char ID_code[12];
    int age;
    bool diabate;
    bool heart;
    int marizi;
    int min;
    int hour;
} tmp;

struct IT
{
    char username[50];
    char pass[50];
};

struct Settings {
    int vaccine_capcity;
    int age_limit;
} settings;

void _time();
void _sort();
int compare(const void *s1, const void *s2);
char *toLower(char *s);
void message(char* msg, bool isError);

void signUp();
bool signIn();

void saveReg();
void loadReg();

void showMenu();

void addPerson();
void editPerson();
void purgePerson();

void Search();
void searchByFamily();
void searchById();
void searchByAge();

void showPerson(int which_person);
void showAllPersons();

void changeAgePriority();
void vaccineStatics();
void changepassword();
void patientAppointments();

void loadPersons();
void savePersons();

void loadSettings();
void saveSettings();

bool getYesNoInput(char *question);
void getStringInput(char *question, char *destionation, bool (*validation)(char *input));
int getIntInput(char *question, bool (*validation)(int input));
void waitForEnter();

bool validateUsername(char *input);
bool validateEmpty(char *input);
bool validateConfirmPassword(char *input);
bool validateAge(int age);
bool validateCode(char *input);
bool validateIDCode(char *input);
bool validateMenuOption(int option);
bool validateEmptyInt(int input);
bool validateVaccineCapacity(int input);

struct IT reg[10];
struct Person person[144];

int main()
{

    loadReg();
    loadPersons();
    loadSettings();
    if (lastPatient)
        _sort();

    printf("\nWelcome...!\n\n");
main:
    if (getYesNoInput("Do you already have an account?"))
    {
        system("cls");
        printf("\n\tLogin:\n\n");
        while (signIn(reg))
            _time();
    }
    else
    {
        system("cls");
        printf("\n\tSignup:\n\n");
        signUp();
        goto main;
    }

    person[0].min = 0;
    person[0].hour = 8;
    while (exit_)
    {
        showMenu();
    }
    return 0;
}

void signUp()
{
    getStringInput("Enter your username", reg[lastITUser].username, validateUsername);

    char confirmpass[50];
    getStringInput("Enter your password", reg[lastITUser].pass, validateEmpty);
    fflush(stdin);
    getStringInput("Enter your password again", confirmpass, validateConfirmPassword);
    fflush(stdin);

    printf("\nyou are signed up successfully!\n");
    printf("Your id is : %d\n", lastITUser + 1);
    Sleep(3000);
    system("cls");

    saveReg();

    lastITUser++;
}

bool signIn()
{
    for (int i = 0; i < 3; i++) // 2 times input only
    {
        char username[100];
        getStringInput("Please enter your username", username, validateEmpty);

        char password[100];
        getStringInput("Please enter your password", password, validateEmpty);

        int user_ID = -1;
        for (int j = 0; j < lastITUser; j++)
        {
            if (strcmp(reg[j].username, username) == 0)
            {
                user_ID = j;
                break;
            }
        }

        if (strcmp(reg[user_ID].pass, password) == 0)
        {
            system("cls");
            message("login was successfull!", false);
            return false; // quites login loop
        }

        if (i < 2)
        {
            printf("username or password is invalid!\nplease try again!\n");
        }
        else
        {
            printf("Too many attempts!please try again after 1 minute\n");
            Sleep(1000);
            return true; // repeats _time loop
        }
    }
}

void addPerson()
{
    system("cls");
    if (vaccine_remained < 1)
    {
        message("no more vaccines availabel.", true);
        
        return;
    }
    while (true)
    {
        getStringInput("Enter firstname", person[lastPatient].first_name, validateEmpty);
        getStringInput("Enter lastname", person[lastPatient].last_name, validateEmpty);
        getStringInput("Enter ID code", person[lastPatient].ID_code, validateIDCode);

        person[lastPatient].age = getIntInput("Enter age", validateEmptyInt);
        if (!validateAge(person[lastPatient].age))
        {
            message("Invalid Age!", true);
            return;
        }
        if (getYesNoInput("history of diabetes?"))
        {
            person[lastPatient].diabate = true;
            person[lastPatient].marizi++;
        }

        if (getYesNoInput("history of heart disease?"))
        {
            person[lastPatient].heart = true;
            person[lastPatient].marizi++;
        }
        message("patient is created.", false);

        if (lastPatient == 0)
        {
            person[0].min = 0;
        }
        else
        {
            person[lastPatient].min = person[lastPatient - 1].min + 5;
            person[lastPatient].hour = person[lastPatient - 1].hour;
            if (person[lastPatient].min == 60)
            {
                person[lastPatient].min = 0;
                person[lastPatient].hour++;
            }
        }

        lastPatient++;
        _sort(person);

        vaccine_remained--;

        if (!getYesNoInput("Continue to add persons?"))
        {
            break;
        }
    }
}

void editPerson()
{
    system("cls");
    char ID_search[12];

    getStringInput("Please enter patient's ID", ID_search, validateEmpty);
    system("cls");
    int cont_change = 1;
    while (cont_change)
    {
        bool contentChanged = false;
        for (int i = 0; i < lastPatient; i++)
        {
            if (strcmp(ID_search, person[i].ID_code) == 0)
            {
                contentChanged = true;
                printf("=================================\n");
                printf("1.name: %s\n", person[i].first_name);
                printf("2.last name: %s\n", person[i].last_name);
                printf("3.age: %d\n", person[i].age);

                printf("4.diabate disease: %s\n", (person[i].diabate ? "yes" : "no"));
                printf("5.heart disease: %s\n", (person[i].heart ? "yes" : "no"));

                printf("6.Change all\n");

                printf("=================================\n");

                int change = getIntInput("Which one do you want to change?(enter number)", validateEmptyInt);
                
                switch (change)
                {

                case 1:
                    getStringInput("Enter new name", person[i].first_name, validateEmpty);
                    break;

                case 2:
                    getStringInput("Enter new last name", person[i].last_name, validateEmpty);
                    break;

                case 3:
                    person[i].age = getIntInput("Enter new age", validateEmptyInt);
                    ;
                    break;

                case 4:
                    if (person[i].diabate = getYesNoInput("do you have diabet?"))
                    {
                        person[i].marizi++;
                    }
                    else
                    {
                        person[i].marizi--;
                    }
                    break;

                case 5:
                    if (person[i].heart = getYesNoInput("do you have heart disease?"))
                    {
                        person[i].marizi++;
                    }
                    else
                    {
                        person[i].marizi--;
                    }
                    break;

                case 6:
                    person[i].marizi = 0;

                    getStringInput("Enter new name", person[i].first_name, validateEmpty);
                    getStringInput("Enter new last name", person[i].last_name, validateEmpty);

                    person[i].age = getIntInput("Enter new age", validateEmptyInt);

                    if (person[i].diabate = getYesNoInput("do you have diabet?"))
                    {
                        person[i].marizi++;
                    }

                    if (person[i].heart = getYesNoInput("do you have heart disease?"))
                    {
                        person[i].marizi++;
                    }

                    break;
                default:
                    break;
                }
                _sort(person);
                message("edited succefully", false);
                break;
            }
        }
        if (contentChanged)
        {
            if (getYesNoInput("Do you want to do any other changes?"))
            {
                cont_change = true;
            }
            else
            {
                cont_change = false;
            }
            system("cls");
        }
        else if (!contentChanged)
        {
            message("ID was not found!\nplease try registering first!", true);
            return;
        }
    }
}

void Search()
{
    while (true)
    {
        system("cls");
        printf("\n\t1.Search by family\n\t2.search by id\n\t3.search by age\n\t4.Back\n");
        int choice = getIntInput("enter desired entry", validateEmptyInt);
        switch (choice)
        {

        case 1:
            searchByFamily(person);
            break;

        case 2:
            searchById(person);
            break;

        case 3:
            searchByAge(person);
            break;

        case 4:
            return;

        default:
            break;
        }

        printf("\n\t1.Continue\n\t2.Back to main menu\n");
        if (getIntInput("Select desired entry", validateEmptyInt) == 2)
        {
            system("cls");
            break;
        }
    }
}

void showMenu()
{
    // system("cls");
    printf("Select an option:\n\n");
    printf("\t1-Add a new person\n");
    printf("\t2-Edit info of registered person\n");
    printf("\t3-Search\n");
    printf("\t4-View vaccine queue\n");
    printf("\t5-Change age priority\n");
    printf("\t6-Vaccine statiscal\n");
    printf("\t7-Change password\n");
    printf("\t8-Exit\n");

    int choice = getIntInput("menu entry", validateEmptyInt);
    switch (choice)
    {
    case 1:
        addPerson();
        break;
    case 2:
        editPerson();
        break;
    case 3:
        Search();
        break;
    case 4:
        patientAppointments();
        break;
    case 5:
        changeAgePriority();
        break;
    case 6:
        vaccineStatics();
        break;
    case 7:
        changepassword();
        break;

    case 8:
        exit_ = 0;
        system("cls");
        break;
    }
}

void searchByFamily()
{
    system("cls");
    char family_search[50];
    getStringInput("Enter family for search", family_search, validateEmpty);

    for (int i = 0; i < lastPatient; i++)
    {
        if (strcmp(family_search, person[i].last_name) == 0)
        {
            system("cls");
            showPerson(i);
            return;
        }
    }
    message("Not Found", true);
}

void searchById()
{
    system("cls");
    char ID_search[12];
    getStringInput("Enter ID for search", ID_search, validateEmpty);
    for (int i = 0; i < lastPatient; i++)
    {
        if (strcmp(ID_search, person[i].ID_code) == 0)
        {
            system("cls");
            showPerson(i);
            return;
        }
    }
    message("Not found", true);
}

void searchByAge()
{
    system("cls");
    int Age_search = getIntInput("Enter Age for search", validateEmptyInt);
    for (int i = 0; i < lastPatient; i++)
    {
        if (Age_search == person[i].age)
        {
            system("cls");
            showPerson(i);
            continue;
        }
    }
    message("Not found", true);
}

void showPerson(int which_person)
{
    printf("=================================\n");
    printf("1.name:              %s\n", person[which_person].first_name);
    printf("2.last name:         %s\n", person[which_person].last_name);
    printf("3.age:               %d\n", person[which_person].age);
    printf("4.ID:                %s\n", person[which_person].ID_code);
    printf("5.diabate disease:   %s\n", (person[which_person].diabate ? "yes" : "no"));
    printf("6.heart disease:     %s\n", (person[which_person].heart   ? "yes" : "no"));
    printf("=================================\n\n");
}

void showAllPersons()
{
    for (size_t i = 0; i < lastPatient; i++)
    {
        showPerson(i);
    }
}

void changeAgePriority()
{
    system("cls");
    printf("Current age priority is: %d\n", settings.age_limit);
    if (!getYesNoInput("Do you want to change it?"))
    {
        message("operation canceled", false);
        return;
    }
    settings.age_limit = getIntInput("Enter the new age priority", validateEmptyInt);
    printf("\n\tnew age priority is %d\n", settings.age_limit);
    saveSettings();
    purgePerson();
    Sleep(3000);
    system("cls");
}

void vaccineStatics()
{
    while (1)
    {
        system("cls");
        printf("\n\t1.Add the number of vaccine\n");
        printf("\t2.view remaining vaccine numbers\n");
        printf("\t3.back\n");
        int choose = getIntInput("select desired entry", validateEmptyInt);
        system("cls"); 
        if (choose == 1)
        {
            system("cls");
            printf("\nthe current number of vaccine capacity is : %d\n", settings.vaccine_capcity);
            int add = getIntInput("How many vaccines do you want to add", validateVaccineCapacity);

            settings.vaccine_capcity = settings.vaccine_capcity + add;
            vaccine_remained = vaccine_remained + add;
            printf("\n\t Info: This is the new vaccine capacity:%d\n", settings.vaccine_capcity);
            saveSettings();
            Sleep(3000);
            continue;
        }
        if (choose == 2)
        {
            system("cls");
            printf("\n\t Info: number of vaccines remaining is : %d\n", vaccine_remained);
            Sleep(3000);
            continue;
        }
        else if (choose == 3)
        {
            system("cls");
            return;
        }
        Sleep(3000);
    }
}

void _time()
{
    for (int i = 1; i <= 3; i++)
    {
        system("cls");
        printf("Please be patient...!\n");
        printf("%d", 60 - i);
        Sleep(1000);
    }
    system("cls");
}

void changepassword()
{
    char passwordcheck[50];
    char usernamecheck[50];
    int _username = -1;
    int _passwordcheck = -1;
    while (_username == -1)
    {
        system("cls");
        getStringInput("Enter your current username", usernamecheck, validateEmpty);
        for (int i = 0; i < lastITUser; i++)
        {
            if (strcmp(usernamecheck, reg[i].username) == 0)
            {
                _username = i;
                break;
            }
        }

        if (_username == -1)
        {
            message("username doesnt exist!", true);
            continue;
        }
    }
    getStringInput("Enter your current password", passwordcheck, validateEmpty);

    if (strcmp(passwordcheck, reg[_username].pass) == 0)
    {
        _passwordcheck = 1;
        getStringInput("Enter new password", reg[_username].pass, validateEmpty);
    }

    if (_passwordcheck == -1)
    {
        message("invalid password!", true);
        return;
    }
    system("cls");
    message("password successfully changed!", false);
    saveReg();
}

void _sort()
{
    qsort(person, lastPatient, sizeof(struct Person), compare);
    for (size_t i = 0; i < lastPatient; i++)
    {
        if (i == 0)
        {
            person[0].min = 0;
            person[0].hour = 8;
        }
        else
        {
            person[i].min = person[i - 1].min + 5;
            person[i].hour = person[i - 1].hour;
            if (person[i].min == 60)
            {
                person[i].min = 0;
                person[i].hour++;
            }
        }
    }

    purgePerson();
    savePersons();
}

void patientAppointments()
{
    for (int i = 0; i < lastPatient; i++)
    {
        printf("\n\n** appointment at: %02d:%02d **\n", person[i].hour, person[i].min);
        showPerson(i);
    }
    waitForEnter();
    system("cls");
    return;
}

void saveReg()
{
    ITfp = fopen("IT_INFO.dat", "w");

    fwrite(&reg, sizeof(struct IT), lastITUser + 1, ITfp);
    fclose(ITfp);
}

void loadReg()
{
    ITfp = fopen("IT_INFO.dat", "r");
    while (fread(reg + lastITUser, sizeof(struct IT), 1, ITfp))
    {
        lastITUser++;
    }
    fclose(ITfp);
}

void savePersons()
{
    Personfp = fopen("Persons.dat", "w");

    fwrite(&person, sizeof(struct Person), lastPatient, Personfp);
    fclose(Personfp);
}

void loadPersons()
{
    Personfp = fopen("Persons.dat", "r");
    while (fread(person + lastPatient, sizeof(struct Person), 1, Personfp))
    {
        lastPatient++;
        vaccine_remained--;
    }
    fclose(Personfp);
}

void saveSettings()
{
    Settingsfp = fopen("Settings.dat", "w");

    fwrite(&settings, sizeof(struct Settings), 1, Settingsfp);
    fclose(Settingsfp);
}

void loadSettings()
{
    Settingsfp = fopen("Settings.dat", "r");
    if (Settingsfp == NULL){
        settings.vaccine_capcity = 70;
        settings.age_limit = 20;
        fclose(Settingsfp);
        return;
    }
    fread(&settings, sizeof(struct Settings), 1, Settingsfp);
    fclose(Settingsfp);
}

bool getYesNoInput(char *question)
{
    char input[50];

    while (1)
    {
        printf("\nQ: %s (Y/N)", question);
        scanf("%s", input);

        if (!strcmp(toLower(input), "y"))
        {
            return true;
        }
        if (!strcmp(toLower(input), "n"))
        {
            return false;
        }

        printf("\nErr: wrong answer!, please answer with either y or n.");
    }
}

void getStringInput(char *question, char *destionation, bool (*validation)(char *input))
{
    char input[50];
    while (true)
    {
        printf("\nQ: %s:", question);
        scanf("%s", input);

        if (validation(input))
        {
            strcpy(destionation, input);
            return;
        }
    }
}

int getIntInput(char *question, bool (*validation)(int input))
{
    int input;
    while (true)
    {
        printf("\nQ- %s:", question);
        scanf("%d", &input);

        if (validation(input))
        {
            return input;
        }
    }
}

bool validateUsername(char *input)
{
    for (int i = 0; i < lastITUser; i++)
    {
        if (strcmp(reg[i].username, input) == 0)
        {
            printf("username has been registered before\nplease try again!\n");
            return false;
        }
    }
    return true;
}

bool validateEmpty(char *input)
{
    return true;
}

bool validateEmptyInt(int input)
{
    return true;
}

bool validateConfirmPassword(char *input)
{
    if (strcmp(input, reg[lastITUser].pass) == 0)
        return true;
    printf("passwords doesn't match!please try again:\n");
    return false;
}

bool validateAge(int age)
{
    if (age < settings.age_limit)
    {
        printf("the age is not in the range! cant register\n");
        return false;
    }
    return true;
}

bool validateMenuOption(int option)
{
    if (option > 8 || option < 1)
    {
        printf("invalid input\nPlease try again!\n");
        return false;
    }
    return true;
}

bool validateIDCode(char *input)
{
    for (int i = 0; i < lastPatient; i++)
    {
        if (strcmp(person[i].ID_code, input) == 0)
        {
            printf("ID has been registered before\nplease try again!\n");
            return false;
        }
    }
    return true;
}

bool validateVaccineCapacity(int input)
{
    if (settings.vaccine_capcity + input >= 145)
    {
        printf("capacity overload!");
        return false;
    }
    return true;
}

char *toLower(char *s)
{
    for (char *p = s; *p; p++)
        *p = tolower(*p);
    return s;
}

void purgePerson()
{
    while (lastPatient >= 0)
    {
        if (person[lastPatient - 1].age >= settings.age_limit)
            return;
        person[--lastPatient] = (struct Person){0, 0, 0, 0, 0, 0, 0, 0, 0};
    }
}

int compare(const void *s1, const void *s2)
{
    struct Person *e1 = (struct Person *)s1;
    struct Person *e2 = (struct Person *)s2;
    if (e1->age > e2->age)
        return -1;
    else if (e1->age == e2->age)
    {
        if (e1->marizi > e2->marizi)
        {
            return -1;
        }
        return 1;
    }
    else
        return 1;
}

void waitForEnter()
{
    char input[1];
    printf("\nI- Press Enter to continue... [ENTER]");
    getc(stdin);
    char c;
    while((c= getchar()) != '\n' && c != EOF);
    return;
}

void message(char* msg, bool isError){
    printf("\n\t%s: %s", (isError ? "Error" : "Info"), msg);
    Sleep(3000);
    system("cls");
}