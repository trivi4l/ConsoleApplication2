#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>

using namespace std;

// Структуры данных
struct Student {
	int id;
	char name[50];
	char group[20];
};

struct Subject {
	int id;
	char title[50];
};

struct Grade {
	int studentId;
	int subjectId;
	int grade;
};

vector<Student> students;
vector<Subject> subjects;
vector<Grade> grades;

// Проверка существования айди студента
bool studentIdExists(int id) {
	for (auto& s : students) {
		if (s.id == id) return true;
	}
	return false;
}

// Функция сохранения
void saveData() {
	// Студенты
	ofstream f1("students.dat", ios::binary);
	for (auto& s : students) f1.write((char*)&s, sizeof(Student));
	f1.close();

	// Дисциплины
	ofstream f2("subjects.dat", ios::binary);
	for (auto& s : subjects) f2.write((char*)&s, sizeof(Subject));
	f2.close();

	// Оценки
	ofstream f3("grades.dat", ios::binary);
	for (auto& g : grades) f3.write((char*)&g, sizeof(Grade));
	f3.close();
}

// Загрузка
void loadData() {
	Student s;
	ifstream f1("students.dat", ios::binary);
	while (f1.read((char*)&s, sizeof(Student))) students.push_back(s);
	f1.close();

	Subject sub;
	ifstream f2("subjects.dat", ios::binary);
	while (f2.read((char*)&sub, sizeof(Subject))) subjects.push_back(sub);
	f2.close();

	Grade g;
	ifstream f3("grades.dat", ios::binary);
	while (f3.read((char*)&g, sizeof(Grade))) grades.push_back(g);
	f3.close();
}

// Функция добавления
void addData() {
	int type;
	cout << "Chto dobavit? (1-student, 2-distsiplina, 3-ocenka): ";
	cin >> type;

	if (type == 1) {
		Student s;
		cout << "ID: "; cin >> s.id;

		// Проверка на айди студента, есть или нет, если нет выдаёт ошибку, что он уже существует
		if (studentIdExists(s.id)) {
			cout << "Oshibka: Student s ID " << s.id << " uzhe sushchestvuet!\n";
			return;
		}

		cout << "Imya: "; cin >> s.name;
		cout << "Gruppa: "; cin >> s.group;
		students.push_back(s);
		cout << "Student dobavlen!\n";
	}
	else if (type == 2) {
		Subject s;
		cout << "ID: "; cin >> s.id;
		cout << "Nazvanie: "; cin >> s.title;
		subjects.push_back(s);
		cout << "Distsiplina dobavlena!\n";
	}
	else if (type == 3) {
		Grade g;
		cout << "ID studenta: "; cin >> g.studentId;
		cout << "ID distsipliny: "; cin >> g.subjectId;
		cout << "Otsenka: "; cin >> g.grade;
		grades.push_back(g);
		cout << "Otsenka dobavlena!\n";
	}
	else {
		cout << "Nevernyy vibor!\n";
	}
}

// Функция просмотра 
void viewData() {
	int type;
	cout << "Chto pokazat? (1-vse, 2-studenty, 3-distsipliny, 4-ocenki): ";
	cin >> type;

	if (type == 1 || type == 2) {
		cout << "\n--- STUDENTY ---\n";
		for (auto& s : students)
			cout << s.id << ". " << s.name << " (" << s.group << ")\n";
	}

	if (type == 1 || type == 3) {
		cout << "\n--- DISTSIPLINY ---\n";
		for (auto& s : subjects)
			cout << s.id << ". " << s.title << "\n";
	}

	if (type == 1 || type == 4) {
		cout << "\n--- OCENKI ---\n";
		for (auto& g : grades)
			cout << "Student " << g.studentId << " -> Distsiplina "
			<< g.subjectId << ": " << g.grade << "\n";
	}
}

// основная функция
int main() {
	loadData();

	int choice;
	do {
		cout << "\n------ SISTEMA OCENOK ------\n";
		cout << "1. Dobavit' dannie\n";
		cout << "2. Prosmotret' dannie\n";
		cout << "3. Sokhranit' i viiti\n";
		cout << "Vibor: ";
		cin >> choice;

		if (choice == 1) addData();
		else if (choice == 2) viewData();
		else if (choice == 3) {
			saveData();
			cout << "Dannie sokhraneny. Vikhod.\n";
		}
	} while (choice != 3);

	return 0;
}