#include <iostream>
#include <string>
using namespace std;
struct NgayThangNam{
	int ngay;
	int thang;
	int nam;
	
	friend istream& operator>>(istream &is,NgayThangNam &ns){
		cout<<"nhap ngay :";
		is>>ns.ngay;
		cout<<"nhap thang :";
		is>>ns.thang;
		cout<<"nhap nam :";
		is>>ns.nam;
		return is;
	}
	friend ostream& operator<<(ostream &os, NgayThangNam &ns){
		os<<ns.ngay<<"/"<<ns.thang<<"/"<<ns.nam;
		return os;
	}
}; 
struct Book{
	string id, name ;
	NgayThangNam nxb;
	int price ; 
	friend istream& operator>>(istream &is ,Book &book){
		cout<<"nhap id sach :"; is>>book.id;
		is.ignore();
		cout<<"nhap ten sach :"; getline(is,book.name);
		cout<<"ngay xuat ban :\n"; is>> book.nxb;
		cout<<"nhap gia sach :"; is>> book.price;
		return is;
	}
	friend ostream& operator<<(ostream &os ,Book &book){
		os<<"id sach :"<<book.id<<endl;
		os<<"ten sach :"<<book.name<<endl;
		os<<"ngay xuat ban :"<<book.nxb<<endl;
		os<<"gia sach :"<<book.price<<endl;
		return os;
	}
};
struct Student{
	string name ,quequan;
	int mssv;
	NgayThangNam ngaysinh;
	Book arr_muon[100];
	int so_muon ;
	Student(){
		so_muon = 0; 
	} 
	friend istream& operator>>(istream &is,Student &student){
		cout<<"nhap ma so sinh vien :";
		is>>student.mssv;
		cout<<"nhap ten sinh vien :";
		is.ignore();
		getline(is,student.name);
		cout<<"nhap que quan sinh vien :";
		getline(is,student.quequan);
		cout<<"nhap ngay thang nam cua sinh vien :"<<endl;
		is>>student.ngaysinh;
		return is;
	}
	friend ostream& operator<<(ostream &os, Student &student){
		os<<"ten sinh vien :"<<student.name<<endl;
		os<<"que quan :"<<student.quequan<<endl;
		os<<"ma so sinh vien :"<<student.mssv<<endl;
		os<<"ngay sinh sinh vien :"<<student.ngaysinh<<endl;
		return os;
	}
};
template <typename T>
void print_item(T* &arr, int size){
	if(size == 0){
		cout<<"danh sach rong!";
		return;
	}
	else{
		for(int i = 0; i < size ;i++){
		cout<<arr[i]<<endl;
		}
	}
}
template <typename T>
int find_item(T* &arr , int size , const string find_name ,string T::*field){
	for(int i = 0 ; i < size ; i++){
		if(!find_name.compare(arr[i].*field)){ return i;}
	}
	return -1;
}
template <typename T>
void show_item(T* &arr, int size , string T::*field ){
	cin.ignore();
	string find_name; 
	cout<<"nhap ten doi tuong can tim :"; getline(cin, find_name);
	int idx = find_item(arr, size , find_name ,field );
	if(idx == -1){
		cout<<"khong tim thay doi tuong !"; 
		return;
	}
	else{
		cout<<arr[idx]<<endl;
	}
}
template <typename T>
void add_item(T* &arr, int &size, const T &new_item){
	int new_size = size + 1;
	T *tmp = new T[new_size];
	for(int i = 0 ; i < size ; i ++){
		tmp[i] = arr[i];
	}
	tmp[new_size-1] = new_item;
	delete[] arr;
	arr = tmp;
	size = new_size;
	cout<<"them thanh cong"<<endl; 
}
template <typename T>
void delete_item(T* &arr , int size , const string &find_name ,string T::*field ){
	int idx = find_item(arr , size , find_name , field );
	if(idx == -1){
		cout<<"khong tim thay doi tuong !";
		return;
	}
	for(int i = idx ; i < size-1 ; i++){
		arr[i] = arr[i + 1];
	}
	int new_size = size -1;
	T *tmp = new T[new_size];
	for(int i = 0 ; i < new_size ; i++){
		tmp[i] = arr[i];
	}
	delete[] arr;
	arr = tmp;
	size = new_size;
	cout<<"xoa thanh cong ";
}
void muon_book(Student* students ,int size1 , Book* books ,int  size2){
	cout<<"nhap ten sinh vien muon sach :";
	cin.ignore();
	string find_name ; getline(cin, find_name);
	int idx_sv = find_item(students , size1 , find_name , &Student::name );
	if(idx_sv == -1){cout<<"khong tim thay sinh vien!"; return;}
	Student &sv = students[idx_sv];
	cout<<"nhap ten sach muon muon :";
	string find_namebook ; getline(cin,find_namebook);
	int idx_bk = find_item(books , size2 , find_namebook ,&Book::name);
	if(idx_bk == -1){cout<<"khong tim thay sach!\n";return;}
	if(sv.so_muon < 100){
		sv.arr_muon[sv.so_muon] = books[idx_bk];
		sv.so_muon++;
		cout<<"sinh vien "<<sv.name<<" da muon sach "<<books[idx_bk].name<<endl;;
	}
	else{
		cout<<"sinh vien da het luot muon";
	}
}
void tra_book(Student* students ,int size1 , Book* books ,int size2){
	cin.ignore();
	cout<<"nhap ten sinh vien tra sach :";
	string find_name ; getline(cin, find_name);
	int indx_sv = find_item(students, size1 , find_name , &Student::name);
	if(indx_sv == -1){cout<<"khong tim thay sinh vien!"; return;}
	cout<<"nhap ten sach muon tra :";
	string find_namebook ; getline(cin,find_namebook);
	int idx_bk = find_item(books , size2 , find_namebook , &Book::name);
	if(idx_bk == -1){cout<<"khong tim thay sach ";return;}
	Student &sv = students[indx_sv];
	int index = -1;
	for(int i = 0 ; i < sv.so_muon ; i++){
		if(!find_namebook.compare(sv.arr_muon[i].name)){
			index = i;
			break; 
		}
	}
	if(index == -1){cout<<"sinh vien khong muon sach nay"; return;}
	cout<<sv.name<<" da tra sach "<<sv.arr_muon[index].name<<endl;
	for(int i = index ;i < sv.so_muon -1 ;i++){
		sv.arr_muon[i] = sv.arr_muon[i + 1];
	}
	sv.so_muon--;
}
void print_arr_somuon(Student *students , int size1){
	cin.ignore();
	cout<<"nhap ten sinh vien muon sach :";
	string find_name ; getline(cin, find_name);
	int index_students = find_item(students, size1 , find_name , &Student::name);
	if(index_students == -1){cout<<"khong tim thay sinh vien!"; return;}
	Student &sv = students[index_students];
	cout<<"danh sach sach sinh vien "<<sv.name<<" da muon"<<endl;
	if(sv.so_muon == 0){
		cout<<"chua muon sach"<<endl; return;
		}
	else{
		for(int i = 0 ; i < sv.so_muon ;i++){
		cout<<i+1<<"."<<sv.arr_muon[i]<<endl;
		}	
	}
}
void all(Student *students, int size1){
	int dem = 0;
	cout<<"so sach dang dc muon :"<<endl;
	for(int i = 0 ; i < size1;i++ ){
		Student &sv = students[i];
		for(int j = 0 ; j < sv.so_muon ;j++){
			cout<<sv.arr_muon[j].name<<endl;
			dem++;
		}  
	}
	if(dem == 0){cout<<"hien tai khong co sach nao duoc muon"; return;
	return;
	}
}
int main_menu(){
	system("cls");
	int chose;
	cout<<"1.quan ly sinh vien"<<endl;
	cout<<"2.quan ly sach"<<endl;
	cout<<"3.quan ly phieu muon"<<endl;
	cout<<"0.thoat chuong trinh"<<endl;
	
	cout<<"lua chon cua ban :";
	cin>>chose;
	return chose;
}	
int menu_student(){
	system("cls");
	int chose;
	cout<<"1.Xem danh sach sinh vien"<<endl;
	cout<<"2.Tim kiem sinh vien"<<endl;
	cout<<"3.Them sinh vien "<<endl;
	cout<<"4.Xoa sinh vien"<<endl;
	cout<<"0.Thoat chuong trinh"<<endl;
	
	cout<<"Lua chon cua ban la :";
	cin>>chose;
	return chose;
}
int menu_book(){
	system("cls");
	int chose;
	cout<<"1.Xem danh sach sach"<<endl;
	cout<<"2.Tim kiem sach"<<endl;
	cout<<"3.Them sach "<<endl;
	cout<<"4.Xoa sach"<<endl;
	cout<<"0.Thoat chuong trinh"<<endl;
	
	cout<<"Lua chon cua ban la :";
	cin>>chose;
	return chose;
}
int menu_muon_tra(){
	system("cls");
	int chose = 0;
	cout<<"1.muon sach"<<endl;
	cout<<"2.tra sach"<<endl;
	cout<<"3.xem danh sach da muon cua sinh vien"<<endl;
	cout<<"4.xem danh sach sach dang duoc muon"<<endl;
	cout<<"0.thoat chuong trinh"<<endl;
	
	cout<<"lua chon cua ban la :"<<endl;
	cin>>chose;
	return chose;
}
int sum(int a ,int b ){
	return a+b;
}
int main(){
	int a = 7 ; b = 8;
	sum(a ,b);
	int size1 = 0, size2 = 0;
	Student *students = new Student[size1];
	Book *books = new Book[size2];
	while(true){
		int chose = main_menu();
		switch(chose){
			case 1:{
				while(true){
					int sub = menu_student();
					system("cls");
					switch(sub){
						case 1:print_item(students , size1);break ;
						case 2:show_item(students , size1 , &Student::name);break ;
						case 3:{
							Student new_student;
							cout<<"nhap thong tin sinh vien "<<endl; cin>>new_student;
							add_item(students , size1 , new_student);
							break ;
						}
						case 4:{
							cin.ignore();
							string name; 
                            cout<<"Nhap ten sinh vien can xoa\n";  getline(cin,name);
                            delete_item(students, size1, name, &Student::name);
                            break;
                        }
						case 0:cout<<"bye bye"<<endl;break;
						default:cout<<"lua chon khong hop le !!!"<<endl;
					}
					cout<<"ban co muon tiep tuc lam viec voi trang quan ly sinh vien ?"<<endl;
					cout<<"nhap 1 de tiep tuc / nhap 0 de thoat :";
					int a ; cin >>a;
					if(a == 0){break ;}
					}
				break;
			}
			case 2:{
				while(true){
					int sub = menu_book();
					system("cls");
					switch(sub){
						case 1:print_item(books, size2);break ;
						case 2:show_item(books , size2 , &Book::name);break ;
						case 3:{
							Book new_book;
							cout<<"nhap sach moi"<<endl; cin>>new_book;
							add_item(books , size2 , new_book);
							break;
						}
						case 4:{
							cin.ignore();
							string name_book ;
							cout<<"nhap ten sach muon xoa "; getline(cin,name_book);
							delete_item(books ,size2 , name_book , &Book::name);
							break;
						}
						case 0:cout<<"bye bye"<<endl;break;
						default:cout<<"lua chon khong hop le";
					}
					cout<<"ban co muon tiep tuc lam viec voi trang quan ly sach ?"<<endl;
					cout<<"nhap 1 de tiep tuc / nhap 0 de thoat :";
					int a ; cin >>a;
					if(a == 0){break ;	}
				}
				break;
			}
		case 3:
			while(true){
				int sub = menu_muon_tra();
				system("cls");
				switch(sub){
					case 1:muon_book(students ,size1 ,books , size2);break;
					case 2:tra_book(students , size1 , books , size2);break;
					case 3:print_arr_somuon(students ,size1);break;
					case 4:all(students, size1);break;
					case 0:cout<<"bye bye"<<endl;break;
					default:cout<<"lua chon khong ton tai";
				}
					cout<<"ban co muon tiep tuc lam viec voi trang quan ly muon tra sach ?"<<endl;
					cout<<"nhap 1 de tiep tuc / nhap 0 de thoat :";
					int a ; cin >>a;
					if(a == 0){	break ;	}
				}
				break;
			case 0:
				cout<<"bye bye";
				return 0;
		}
	}
}
