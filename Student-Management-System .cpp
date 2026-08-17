#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <vector>
#include <sstream>
#include <fstream> 
using namespace std;
class Student
{
	private : 
		int id;
		string name;
		int age;
		string gender;
		string provine;
		string phone;
	public :
		Student()
		{
			id      = 0;
			name    = "Unknow";
			age     = 0;
			gender  = "m/f";
			provine = "...";
			phone   = "000-000-000";
		}
		Student(int ID, string Name, int Age, string Gender, string Provine, string Phone)
			{
			    id      = ID;
			    name    = Name;
			    age     = Age;
			    gender  = Gender;
			    provine = Provine;
			    phone   = Phone;
			}
		
		// Getter
		int getid	     () const {return id;}
		string getname   () const {return name;}
		int getage       () const {return age;}
		string getgender () const {return gender;}
		string getprovine() const {return provine;}
		string getphone  () const {return phone;}
		
		void Input()
		{
			cout <<"Enter ID      : ";
			cin  >>id;
			cout <<"Enter Age     : ";
			cin  >>age;
			
			cin.ignore(1000,'\n');
			cout <<"Enter Name    : ";
			getline(cin,name);
			cout <<"Enter Gender  : ";
			getline(cin,gender);
			cout <<"Enter Provine : ";
			getline(cin,provine);
			cout <<"Enter Phone   : ";
			getline(cin,phone);
			
		}
		void Display() const
		{
//				cout <<left
//				 <<setw(5)  <<"ID"	
//				 <<setw(15) <<"NAME" 
//				 <<setw(10)  <<"AGE"
//				 <<setw(15) <<"GENDER"
//				 <<setw(15) <<"PROVINE"
//				 <<setw(25) <<"PHONE"
//				 <<endl;
//				cout <<string(70,'-')<<endl;
				 cout <<left
				 <<setw(5)  <<id	
				 <<setw(15) <<name
				 <<setw(10)  <<age
				 <<setw(15) <<gender
				 <<setw(15) <<provine
				 <<setw(25) <<phone
				 <<endl;
		}
				void Update()
		{
		    cout << "Enter Age     : ";
		    cin >> age;
		
		    cin.ignore(1000, '\n');
		
		    cout << "Enter Name    : ";
		    getline(cin, name);
		
		    cout << "Enter Gender  : ";
		    getline(cin, gender);
		
		    cout << "Enter Provine : ";
		    getline(cin, provine);
		
		    cout << "Enter Phone   : ";
		    getline(cin, phone);
		}
			
};

void SaveData(const vector<Student>&studentlist)
{
	ofstream file("student-list.txt");
	if(!file)
	{
		cout <<"\033[31mCAN NOT OPEN FILE\033[0m";
		return;
	}
	
	for(const auto & stu : studentlist)
	{
		file<<stu.getid     () <<","
			<<stu.getname   () <<","
			<<stu.getage    () <<","
			<<stu.getgender () <<","
			<<stu.getprovine() <<","
			<<stu.getphone  () <<endl;
			
	}
	file.close();
	cout <<"\033[32mDATA SAVE SUCCESSFULL!\033[0m";
}

void LoadData(vector<Student>&studentlist)  /// no const
{
	ifstream file("student-list.txt");
	if(!file)
	{
		cout <<"\033[31mCAN NOT OPEN FILE\033[0m";
		return;
	}
	studentlist.clear();
	string line;
	while(getline(file,line))
	{
		cout <<line<<endl;
		if(line.empty()) continue;
		
		
		stringstream ss(line); // allow (,)
		
		//int -> string
		string id;
		string name;
		string age;
		string gender;
		string provine;
		string phone;
		
		getline(ss,id     ,',');
		getline(ss,name   ,',');
		getline(ss,age    ,',');	
		getline(ss,gender ,',');
		getline(ss,provine,',');
		getline(ss,phone  ,',');
		
		// string => int
		
		int strid = stoi(id);
		int strage = stoi(age);
		
		studentlist.push_back(Student(strid,name,strage,gender,provine,phone));
	}
	file.close();
    cout << "\033[32mDATA LOADED SUCCESSFUL!\033[0m";
}
int main()
{
	// ?? This line unlocks emoji support on Windows terminals
    #if defined(_WIN32) || defined(_WIN64)
    system("chcp 65001 > nul");
    #endif
    time_t timestamp;
    bool running = true;
    int op;
    vector <Student> studentlist;
    studentlist.push_back(Student(1,"Sok",22,"M","PP","000-000-000"));
    while(running)
    {
    	
    	time (&timestamp);
    	cout <<"\n"<<string(45,'=')<<endl;
    	cout <<"\t🏫 STUDENT MANAGEMENT SYSTEM 🏫"<<endl;
    	cout <<string(45,'=')<<endl;
    	cout <<"\033[32mSYSTEM TIMER : \033[0m"<<"⏲️ "<<ctime(&timestamp);
    	cout <<string(45,'-')<<endl;
    	cout <<"1. VIEW STUDENT 📋"<<endl;
    	cout <<"2. ADD STUDENT  ➕"<<endl;
    	cout <<"3. DELETE STUDENT 🗑️"<<endl;
    	cout <<"4. SEARCH STUDENT 🔎"<<endl;
    	cout <<"5. UPDATE STUDENT 📝"<<endl;
    	cout <<"6. SAVE DATA 📥"<<endl;
		cout <<"7. LOAD DATA 📤"<<endl;
		cout <<"0. EXI ✖️"<<endl;
		//system("cls");
		cout <<string(20,'~')<<endl;
		cout <<"\033[32mCHOOSE AN OPTION : \033[0m";
		
		if(!(cin>>op))
		{
			cin.clear();
			cin.ignore(1000,'\n');
			cout <<"\033[32mINVALID CHOOSE(NUMBER ONLY)! TRY AGAIN...";
			continue;
		}
		cout <<string(20,'~')<<endl;
		switch(op)
		{
			case 1: 
			{
				cout <<"============================ VIEW STUDENT ============================"<<endl;
				if(studentlist.empty())
				{
					cout <<"\033[32mNO STUDENT IN LIST!\033[0m";
					break;
				}
				else
				{
					cout <<left
					 <<setw(5)  <<"ID"	
					 <<setw(15) <<"NAME" 
					 <<setw(10)  <<"AGE"
					 <<setw(15) <<"GENDER"
					 <<setw(15) <<"PROVINE"
					 <<setw(25) <<"PHONE"
					 <<endl;
					cout <<string(70,'-')<<endl;
					for(const Student&stu : studentlist)
					{
						stu.Display();
					}					
				}
			}break;
		case 2:
			{
				cout <<"============================ ADD STUDENT ============================"<<endl;
				Student addStu;
				addStu.Input();
				studentlist.push_back(addStu);
				cout <<"\033[32mADDING SUCCESSFULLL!\033[0m";
			}	break;
		case 3:
			{
				bool found = false;
				int searchID;
				
				cout <<"============================ DELETE STUDENT ============================"<<endl;
				if(studentlist.empty())
				{
					cout <<"\033[32mNO STUDENT IN LIST!\033[0m";
					break;
				}
				else
				{
					cout <<"Enter id to delete : ";
					if(!(cin>>searchID))
					{
						cin.clear();
						cin.ignore(1000,'\n');
						cout <<"\033[31mINVALID ENTER!TRY AGAIN ... \033[0m";
						break;
					}
					for (auto it=studentlist.begin();it!=studentlist.end();++it)
					{
						if(it->getid()==searchID)
						{
							studentlist.erase(it);
							found = true;
							cout <<"\033[32mSTUDENT DELETE SUCCESSFULL!\033[0m";
							break;
						}
					}
					if(!found)
					{
						cout <<"\033[31mID NOT FOUND IN STUDENT LIST\033[0m";
						break;
					}
				}
			}  break;	
		case 4:
			{
				int searchID;
				bool found = false;
				
				
				cout <<"============================ SEARCH STUDENT ============================"<<endl;
				if(studentlist.empty())
				{
					cout <<"\033[32mNO STUDENT IN LIST!\033[0m";
					break;
				}
				else
				{
					cout <<"Enter id to research : ";
					if(!(cin>>searchID))
					{
						cin.clear();
						cin.ignore(1000,'\n');
						cout <<"\033[31mINVALID ENTER!TRY AGAIN ... \033[0m";
						break;
					}
					for(auto it=studentlist.begin();it!=studentlist.end();++it)
					{
						if(it->getid()==searchID)
						{
							cout <<"\033[32mID FOUND\033[0m"<<endl;
							cout <<left
							 <<setw(5)  <<"ID"	
							 <<setw(15) <<"NAME" 
							 <<setw(10)  <<"AGE"
							 <<setw(15) <<"GENDER"
							 <<setw(15) <<"PROVINE"
							 <<setw(25) <<"PHONE"
							 <<endl;
							cout <<string(70,'-')<<endl;
							it->Display();
							cout <<"\033[32mSUCESSFUL SEARCHING \033[0m";
							found = true;
							break;
						}
					}
					if(!found)
					{
						cout <<"\033[31mID NOT FOUND IN STUDENT LIST\033[0m";
						break;
					}
				}
			} break; 
		case 5:
			{
				int searchID;
				bool found = false;
				
				cout <<"============================ UPDATE STUDENT ============================"<<endl;
				if(studentlist.empty())
				{
					cout <<"\033[32mNO STUDENT IN LIST!\033[0m";
					break;
				}
				else
				{
					cout <<"Enter id to update : ";
					if(!(cin>>searchID))
					{
						cin.clear();
						cin.ignore(1000,'\n');
						cout <<"\033[31mINVALID ENTER!TRY AGAIN ... \033[0m";
						break;
					}
					for(auto it=studentlist.begin();it!=studentlist.end();++it)
					{
						if(it->getid()==searchID)
						{
							cout <<"\033[32mID FOUND!UPDATE STUDENT BELOW :\033[0m"<<endl;
							it->Update();
							found = true;
							cout <<"\033[32mSTUDENT UPDATE SUCESSFUL\033[0m";
							break;
						}
					}
					if(!found)
					{
						cout <<"\033[31mID NOT FOUND IN STUDENT LIST\033[0m";
						break;
					}
				}
			}	break; 	
		case 6:
			{
				cout <<"============================ SAVE DATA ============================"<<endl;
				if(studentlist.empty())
				{
					cout <<"\033[32mNO STUDENT IN LIST!\033[0m";
					break;
				}
				else
				{
					SaveData(studentlist);
					break;
				}
			}	break;
		case 7:
			{			
					cout <<"============================ LOAD DATA ============================"<<endl;
					LoadData(studentlist);
				
			}	break;
									
		case 0:
		{
			running = false;
			cout << "\033[32mSYSTEM EXIT... GOODBYE!\033[0m" << endl;
			break;
		}
		default : 
		{
			cout << "\033[31mINVALID CHOICE (0-7 ONLY)!\033[0m" ;
			break;
		}	
		}
	}
	return 0;
}
