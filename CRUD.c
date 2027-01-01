// CRUD operations framework.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FIELD_NAME_LENGTH 30
#define FLAG_LENGTH 1
#define FIELD_VALUE_LENGTH 30
#define MENU_LINE_LENGTH 200
#define DATA_FILE "data.dat"
#define MENU_CONFIGURATION_FILE "menu.cfg"
#define FIELDS_CONFIGURATION_FILE "fields.cfg"
#define REMOVE_NEW_LINE(buf) ((buf)[strcspn(buf, "\r\n")] = '\0')

void showFileErrorMsg();
void showMenu();
void create();
int getRecordSize(FILE *fp_fields);
void display();
void update();
void delete();

int main()
{
    while(1)
    {
        system("cls");
        showMenu();
        system("pause");
    }
    return 0;
}

void showFileErrorMsg()
{
    printf("Unable to access the file!\n");
}

void showMenu()
{
    int choice;
    FILE *fp_menu = fopen(MENU_CONFIGURATION_FILE,"r");
    if(fp_menu == NULL)
    {
        showFileErrorMsg();
        return;
    }
    char menu_line[MENU_LINE_LENGTH];
    while (fgets(menu_line, MENU_LINE_LENGTH, fp_menu))
    {
        printf("%s", menu_line);
    }
    printf("\nEnter your choice: ");
    scanf("%d", &choice);
    switch (choice)
    {
    case 1:
        create();
        break;
    case 2:
        display();
        break;
    case 3:
        update();
        break;
    case 4:
        delete();
        break;
    case 5:
        exit(0);
    default:
        printf("Invalid choice! try again\n");
        break;
    }
}

void create()
{
    FILE *fp_fields = fopen(FIELDS_CONFIGURATION_FILE, "r");
    if (fp_fields == NULL)
    {
        showFileErrorMsg();
        return;
    }
    FILE *fp_data = fopen(DATA_FILE, "ab");
    if (fp_data == NULL)
    {
        fclose(fp_fields);
        showFileErrorMsg();
        return;
    }
    char field_name[FIELD_NAME_LENGTH];
    char field_value[FIELD_VALUE_LENGTH];
    char flag = '1';
    fwrite(&flag , FLAG_LENGTH, 1, fp_data);
    getchar();
    while (fgets(field_name, FIELD_NAME_LENGTH, fp_fields))
    {
        REMOVE_NEW_LINE(field_name);
        printf("Enter %s: ", field_name);
        fgets(field_value, FIELD_VALUE_LENGTH, stdin);
        fwrite(field_value, FIELD_VALUE_LENGTH, 1, fp_data);
    }
    fclose(fp_data);
    fclose(fp_fields);
    printf("\nRecord created succesfully.\n");
}

int getRecordSize(FILE *fp_fields)
{
	rewind(fp_fields);
    char field_name[FIELD_NAME_LENGTH];
    int field_count = 0;
    while (fgets(field_name, FIELD_NAME_LENGTH, fp_fields))
    {
        field_count++;
    }
    return (field_count * FIELD_VALUE_LENGTH);
}

void display()
{
    FILE *fp_fields = fopen(FIELDS_CONFIGURATION_FILE, "r");
    if (fp_fields == NULL)
    {
        showFileErrorMsg();
        return;
    }
    FILE *fp_data = fopen(DATA_FILE, "rb");
    if (fp_data == NULL)
    {
        fclose(fp_fields);
        showFileErrorMsg();
        return;
    }
    char field_name[FIELD_NAME_LENGTH];
    char field_value[FIELD_VALUE_LENGTH];
    char flag;
    getchar();
    int recordSize = getRecordSize(fp_fields);
    while (fread(&flag, FLAG_LENGTH, 1, fp_data))
    {
        rewind(fp_fields);
        if (flag == '1')
        {
            while (fgets(field_name, FIELD_NAME_LENGTH, fp_fields))
            {
                REMOVE_NEW_LINE(field_name);
                fread(field_value, FIELD_VALUE_LENGTH, 1, fp_data);
                printf("%s: %s", field_name, field_value);
            }
            printf("----------------------------------\n");
        }
        else
        {
        	fseek(fp_data, recordSize, SEEK_CUR);
		}
    }
    fclose(fp_data);
    fclose(fp_fields);
    printf("\nAll Records displayed succesfully.\n");
}

void update()
{
    FILE *fp_fields = fopen(FIELDS_CONFIGURATION_FILE, "r");
    if (fp_fields == NULL)
    {
        showFileErrorMsg();
        return;
    }
    FILE *fp_data = fopen(DATA_FILE, "rb+");
    if (fp_data == NULL)
    {
        fclose(fp_fields);
        showFileErrorMsg();
        return;
    }
    char field_name[FIELD_NAME_LENGTH];
    char field_value[FIELD_VALUE_LENGTH];
    char flag;
    char id[FIELD_VALUE_LENGTH];
    int found = 0;
    getchar();
    fgets(field_name, FIELD_NAME_LENGTH, fp_fields);
    REMOVE_NEW_LINE(field_name);
    printf("Enter %s to update details: ", field_name);
    fgets(id, FIELD_VALUE_LENGTH, stdin);
    int recordSize = getRecordSize(fp_fields);
    while (fread(&flag, FLAG_LENGTH, 1, fp_data))
    {
        rewind(fp_fields);
        if (flag == '1')
        {
            fgets(field_name, FIELD_NAME_LENGTH, fp_fields);
            fread(field_value, FIELD_VALUE_LENGTH, 1, fp_data);
            if(strcmp(id, field_value) == 0)
            {
                found = 1;
                REMOVE_NEW_LINE(field_name);
                printf("Enter New Details of %s: %s",field_name, field_value);
                fseek(fp_data, 0, SEEK_CUR);
                while (fgets(field_name, FIELD_NAME_LENGTH, fp_fields))
                {
                    REMOVE_NEW_LINE(field_name);
                    printf("Enter %s: ", field_name);
                    fgets(field_value, FIELD_VALUE_LENGTH, stdin);
                    fwrite(field_value, FIELD_VALUE_LENGTH, 1, fp_data);
                }
                break;
            }
        }
        else
		{
        	fseek(fp_data, recordSize, SEEK_CUR);
        	continue;
		}
		fseek(fp_data, (recordSize - FIELD_VALUE_LENGTH),SEEK_CUR);
    }
    fclose(fp_data);
    fclose(fp_fields);
    if(found) {
        printf("\nRecord updated succesfully.\n");
    }else {
        printf("Record not found!\n\n");
    }
}

void delete()
{
    FILE *fp_fields = fopen(FIELDS_CONFIGURATION_FILE, "r");
    if (fp_fields == NULL)
    {
        showFileErrorMsg();
        return;
    }
    FILE *fp_data = fopen(DATA_FILE, "rb+");
    if (fp_data == NULL)
    {
        fclose(fp_fields);
        showFileErrorMsg();
        return;
    }
    char field_name[FIELD_NAME_LENGTH];
    char field_value[FIELD_VALUE_LENGTH];
    char flag;
    char id[FIELD_VALUE_LENGTH];
    int found = 0;
    getchar();
    fgets(field_name, FIELD_NAME_LENGTH, fp_fields);
    REMOVE_NEW_LINE(field_name);
    printf("Enter %s to delete record: ", field_name);
    fgets(id, FIELD_VALUE_LENGTH, stdin);
	int recordSize = getRecordSize(fp_fields);
    while (fread(&flag, FLAG_LENGTH, 1, fp_data))
    {
        rewind(fp_fields);
        if (flag == '1')
        {
            fgets(field_name, FIELD_NAME_LENGTH, fp_fields);
            fread(field_value, FIELD_VALUE_LENGTH, 1, fp_data);
            if(strcmp(id, field_value) == 0)
            {
                found = 1;
                flag = '0';
                fseek(fp_data, -(FIELD_VALUE_LENGTH + 1), SEEK_CUR);
                fwrite(&flag, FLAG_LENGTH, 1, fp_data);
                break;
            }
        }
        else
		{
        	fseek(fp_data, recordSize, SEEK_CUR);
        	continue;
		}
		fseek(fp_data, (recordSize - FIELD_VALUE_LENGTH),SEEK_CUR);
    }
    fclose(fp_data);
    fclose(fp_fields);
    if(found) {
        printf("\nRecord deleted succesfully.\n");
    }else {
        printf("Record not found!\n\n");
    }
}