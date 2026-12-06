#include<stdio.h>
#include<stdlib.h>
#include <string.h>
#include<time.h>
#define Max_Devices 10
#define TEMP_LIMIT 30
struct Device{
	int id;
	char name[30];
	char type[20];
	int status;
	int temperature;
};
struct Device devices[Max_Devices];
int deviceCount  = 0;

void registerDevice();
void displayDevice();
void controlDevice();
void searchDevice();
void generateTemperature();
void autoFanControl();
void saveToFile();
void loadFromFile();

int main()
{
	int choice;
	srand(time(NULL));
	loadFromFile();
	while(1)
	{
		printf("\n====Smart Device Management System====\n");
		printf("1.Register new Device\n");
		printf("2.Display All Devices\n");
		printf("3.Turn ON/OFF\n");
		printf("4.Search Device\n");
		printf("5.Generate Temperature Reading\n");
		printf("6.Save and Exit\n");
		printf("Enter your choice\n");
		scanf("%d", & choice);
		
		switch(choice)
		{
			case 1: registerDevice();
			break;
			case 2: displayDevice();
			break;
			case 3: controlDevice();
			break;
			case 4: searchDevice();
			break;
			case 5: generateTemperature();
			break;
			case 6: saveToFile();printf("Your Data is saved!\n"); return 0;
			default: printf("Invalid Choice\n");
			
		}
	}
}
void registerDevice()
{
	//int id; char device_name[30], type[20];
	if (deviceCount >= Max_Devices)
	{
		printf("Sorry! Memory Full\n");
		return ;
	}
	struct Device *d= & devices[deviceCount];
	printf("Enter Device ID\n");
	scanf("%d", &d-> id);
	printf("Enter the name of Device\n");
	scanf(" %[^\n]",d-> name);
	printf("Enter Device Type\n");
	scanf(" %[^\n]",d-> type);
	d->status = 0;
	d->temperature = 0;
	deviceCount++;
	printf("Device is Registered Successfully\n");
	saveToFile();
}

void displayDevice()
{
	if ( deviceCount==0)
	{
		printf("No Device is found");
		return;
	}
	printf("==All Devices==\n");
	for( int i=0; i<deviceCount; i++)
	{
	printf("ID: %d | Name: %s | Type: %s | Status: %s\n", devices[i].id, devices[i].name, devices[i].type, devices[i].status? "ON": "OFF" );
	if (strcmp(devices[i].type, "Sensor")== 0)
	{
		printf("Temp= %dC", devices[i].temperature);
	}
	printf("\n");
}
}

void controlDevice()
{
	int id, choice;
	printf("Enter Device ID to control:\n");
	scanf("%d", &id);
	for(int i=0; i< deviceCount; i++)
	{
		printf("1.Turn ON\n2.Turn OFF\n");
		scanf("%d", &choice);
		if( choice==1)
		{
			devices[i].status = 1;
			printf("%s is ON now\n", devices[i].name);
		}
		else
		{
			devices[i].status =0;
			printf("%s is OFF now\n", devices[i].name);
		}
		saveToFile();
		return ;
	}
	printf("Device not found\n");
}

void searchDevice()
{
	int id;
	printf("Enter Device ID to search\n");
	scanf("%d", & id);
	for ( int i=0; i<deviceCount; i++)
	{
		if( devices[i].id == id)
		{
			printf("FOUND! ID: %d | Name: %s | Type: %s | Status: %s\n", devices[i].id, devices[i].name, devices[i].type, devices[i].status? "ON": "OFF");
			return ; 
		}
	}
	printf("NOT FOUND");
}

void generateTemperature()
{
	int temp= 20+ rand() % 21;
	printf("\nCurrent Temperature: %d C\n", temp);
	for (int i=0; i<deviceCount; i++)
	{
		if( strcmp(devices[i].type, "Sensor")==0)
		{
			devices[i].temperature = temp;
		}
	}
	if (temp > TEMP_LIMIT)
	{
		printf("ALERT: HIGH TEMPERATURE!!!!\n");
		autoFanControl();
	}
	else
	{
		printf("Temperature is Normal.\n");
	}
	saveToFile();
}

void autoFanControl()
{
	for( int i=0; i< deviceCount; i++)
	{
		if(strcmp(devices[i].type, "Fan")==0)
		{
			devices[i].status =1;
			printf("Auto Fan Control: %s turned ON.\n", devices[i].type);
		}
	}
}

void saveToFile()
{
	FILE *fp= fopen("devices.txt", "w");
	if (fp==NULL)
	{
		printf("Error Opening File!\n");
		return ;
	}
	for ( int i=0; i<deviceCount; i++)
	{
		fprintf(fp, "%d %s %s %d %d\n",devices[i].id, devices[i].name, devices[i].type, devices[i].status, devices[i].temperature);
	}
	fclose(fp);
}

void loadFromFile()
{
	FILE *fp= fopen("devices.txt", "r");
	if(fp==NULL)
	 return;
	while(fscanf(fp ,"%d %s %s %d %s", &devices[deviceCount].id, devices[deviceCount].name, devices[deviceCount].type, &devices[deviceCount].status, &devices[deviceCount].temperature)!=EOF)
	{
		deviceCount++;
	}
	fclose(fp);
}



