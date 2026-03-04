#include<bits/stdc++.h>
using namespace std;
struct User{
	string name;
	string username;
	string role;
	string password;
};
struct Payment{
	int id;
	string student;
	string date;
	string type;
	double amount;
};
vector<User>users;
vector<Payment>payments;
void registerUser(){
	User u;
	cout<<"Enter Username:";
	cin>>u.username;
	cout<<"Enter Name:";
	cin>>u.name;
	cout<<"Enter Role(Admin/Cashier/Student):";
	cin>>u.role;
	cout<<"Enter Password:";
	cin>>u.password;
	users.push_back(u);
	cout<<"Registered Successfully!\n"<<endl;
}
User* login(){
	string username,password;
	cout<<"Enter Username:";
	cin>>username;
	cout<<"Enter Password:";
	cin>>password;
	for(int i=0;i<users.size();i++){
		if(users[i].username==username&&users[i].password==password){
			cout<<"Login Sucessful!\n"<<endl;
			return &users[i];
		}
	}
	cout<<"Login Failed!\n"<<endl;
	return NULL;
}
void addPayment(){
	Payment p;
	cout<<"Enter Payment ID:";
	cin>>p.id;
	cout<<"Enter Student username:";
	cin>>p.student;
	cout<<"Enter Payment Type:";
	cin>>p.type;
	cout<<"Enter Payment Amount:";
	cin>>p.amount;
	cout<<"Enter Payment Date(DD-MM-YYYY):";
	cin>>p.date;
	payments.push_back(p);
	cout<<"Payment Added Sucessfully!\n"<<endl;
}
void viewAllPayments(){
	if(payments.empty()){
		cout<<"No Payment found!\n"<<endl;
	}
	for(int i=0;i<payments.size();i++){
		cout<<payments[i].id<<"|";
		cout<<payments[i].student<<"|";
		cout<<payments[i].type<<"|";
		cout<<payments[i].amount<<"|";
		cout<<payments[i].date<<"\n"<<endl;
	}
}
void filterByFineType(){
	string fineType;
	cout<<"Enter fine type to filter:";
	cin>>fineType;
	for(int i=0;i<payments.size();i++){
		if(payments[i].type==fineType){
			cout<<payments[i].id<<"|";
			cout<<payments[i].student<<"|";
			cout<<payments[i].amount<<"|";
			cout<<payments[i].date<<"\n"<<endl;
		}
	}
}
void filterByStudent(){
	string fstudent;
	cout<<"Enter student username to filter:";
	cin>>fstudent;
	for(int i=0;i<payments.size();i++){
		if(payments[i].student==fstudent){
			cout<<payments[i].id<<"|";
			cout<<payments[i].type<<"|";
			cout<<payments[i].amount<<"|";
			cout<<payments[i].date<<"\n"<<endl;
		}
	}
}
void filterByDate(){
	string fdate;
	cout<<"Enter Date to filter(DD-MM-YYYY):";
	cin>>fdate;
	for(int i=0;i<payments.size();i++){
		if(payments[i].date==fdate){
			cout<<payments[i].id<<"|";
			cout<<payments[i].student<<"|";
			cout<<payments[i].type<<"|";
			cout<<payments[i].amount<<"\n"<<endl;
		}
	}
}
void filterFineTypeWithDateRange(){
	string fineType,startDate,endDate;
	cout<<"Enter fine type to filter:";
	cin>>fineType;
	cout<<"Enter Start Date Range to filter(DD-MM-YYYY):";
	cin>>startDate;
	cout<<"Enter End Date Range to filter(DD-MM-YYYY):";
	cin>>endDate;
	for(int i=0;i<payments.size();i++){
		if(payments[i].type==fineType&&(payments[i].date>=startDate&&payments[i].date<=endDate)){
			cout<<payments[i].id<<"|";
			cout<<payments[i].student<<"|";
			cout<<payments[i].amount<<"\n"<<endl;
		}
	}
}
void updatePayment(){
	int p_id;
	cout<<"Enter payment id to update:";
	cin>>p_id;
	for(int i=0;i<payments.size();i++){
		if(payments[i].id==p_id){
			double newAmount;
			cout<<"Enter amount to update:";
			cin>>newAmount;
			payments[i].amount=newAmount;
			cout<<"Payment Updated Sucessfully!\n"<<endl;
			return;
		}
	}
	cout<<"Payment not found!\n"<<endl;
}
void deletePayment(){
	int p_id;
	cout<<"Enter payment id to delete:";
	cin>>p_id;
	for(int i=0;i<payments.size();i++){
		if(payments[i].id==p_id){
			payments.erase(payments.begin()+i);
			cout<<"Payment Deleted Sucessfully!\n"<<endl;
			return;
		}
	}
	cout<<"Payment not found!\n"<<endl;
}
void viewProfile(User u){
	cout<<"	PROFILE	"<<endl;
	cout<<"UserName: "<<u.username<<endl;
	cout<<"Role: "<<u.role<<endl;
	cout<<"Name: "<<u.name<<"\n"<<endl;
}
void editProfile(User &u){
	int choice;
	cout<<"1.Username"<<endl;
	cout<<"2.Password"<<endl;
	cout<<"Enter your choice:";
	cin>>choice;
	switch(choice){
		case 1:{
			string uname;
			cout<<"Enter new Username:";
			cin>>uname;
			u.username=uname;
			cout<<"Profile edited Successfully!\n"<<endl;
			break;
		}
		case 2:{
			string pwd;
			cout<<"Enter new Password:";
			cin>>pwd;
			u.password=pwd;
			cout<<"Profile edited Successfully!\n"<<endl;
			break;
		}
		default:{
			cout<<"Invalid Choice!\n"<<endl;
			break;
		}
	}
}
int main(){
	users.push_back({"Administrator","admin","Admin","admin123"});
	int choice;
	while(true){
		cout<<"1.Register"<<endl;
		cout<<"2.Login"<<endl;
		cout<<"3.Exit"<<endl;
		cout<<"Enter choice(1/2/3):";
		cin>>choice;
		if(choice==1){
			registerUser();
		}
		else if(choice==2){
			User* loggedIn=login();
			if(loggedIn==NULL)
			continue;
			else if(loggedIn->role=="Admin"){
				int ch;
				do{
					cout<<"1.View all student payments\n";
					cout<<"2.Filter payments by fine type\n";
					cout<<"3.Filter payments by student\n";
					cout<<"4.Filter payments by date\n";
					cout<<"5.Filter specific fine type within date range\n";
					cout<<"6.Add payment\n";
					cout<<"7.Update payment\n";
					cout<<"8.Delete payment\n";
					cout<<"9.Logout\n";
					cout<<"Enter Choice:";
					cin>>ch;
					switch(ch){
						case 1:{
							viewAllPayments();
							break;
						}
						case 2:{
							filterByFineType();
							break;
						}
						case 3:{
							filterByStudent();
							break;
						}
						case 4:{
							filterByDate();
							break;
						}
						case 5:{
							filterFineTypeWithDateRange();
							break;
						}
						case 6:{
							addPayment();
							break;
						}
						case 7:{
							updatePayment();
							break;
						}
						case 8:{
							deletePayment();
							break;
						}
					}
				}while(ch!=9);
			}
			else if(loggedIn->role=="Cashier"){
				int ch;
				do{
					cout<<"1.Add payment\n";
					cout<<"2.Update payment\n";
					cout<<"3.Delete payment\n";
					cout<<"4.Logout\n";
					cout<<"Enter Choice:";
					cin>>ch;
					switch(ch){
						case 1:{
							addPayment();
							break;
						}
						case 2:{
							updatePayment();
							break;
						}
						case 3:{
							deletePayment();
							break;
						}
					}
				}while(ch!=4);
			}
			else if(loggedIn->role=="Student"){
				int ch;
				do{
					cout<<"1.View Profile\n";
					cout<<"2.Edit Profile\n";
					cout<<"3.Logout\n";
					cout<<"Enter Choice:";
					cin>>ch;
					switch(ch){
						case 1:{
							viewProfile(*loggedIn);
							break;
						}
						case 2:{
							editProfile(*loggedIn);
							break;
						}
					}
				}while(ch!=3);
			}
		}
		else{
			cout<<"Exiting program!"<<endl;
			break;
		}
	}
	return 0;
}
