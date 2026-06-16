#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;


void weiteFile(string filePath);
void readFile(string filePath, vector<int>& vector);
template <typename T>
void printVector(vector<T> vector);
void writeFileVector(string filePath, vector<int> vector);
void readFileVector(string filePath);

void main()
{
	const string firstFilePath = "numers_1.curasao";
	const string secondFilePath = "numbers_2.caboverde";
	const string vectorFilePath = "aguanteBoca.vokita";

	vector<int> numbers;

	weiteFile(firstFilePath);
	weiteFile(secondFilePath);

	readFile(firstFilePath, numbers);
	readFile(secondFilePath, numbers);

	printVector(numbers);

	sort(numbers.begin(), numbers.end());

	auto newEnd = unique(numbers.begin(), numbers.end());

	numbers.erase(newEnd, numbers.end());

	printVector(numbers);

	writeFileVector(vectorFilePath, numbers);

	readFileVector(vectorFilePath);

	cin.get();
}

void weiteFile(string filePath)
{
	int numbersCount = 0;

	cout << "Enter the number of numbers: ";
	cin >> numbersCount;

	int* numbers = new int[numbersCount];
	int* aux = numbers;

	for (int i = 0; i < numbersCount; i++, aux++)
	{
		cout << "Enter the number[" << i << "]:";
		cin >> *aux;
	}
	aux = numbers;


	ofstream outputStream = ofstream();

	outputStream.open(filePath, ios::out | ios::binary);

	outputStream.write(reinterpret_cast<char*>(&numbersCount), sizeof(int));

	outputStream.write(reinterpret_cast<char*>(numbers), sizeof(int) * numbersCount);

	outputStream.close();

	delete[] numbers;
}

void readFile(string filePath, vector<int>& vector)
{
	ifstream inputStream = ifstream();


	inputStream.open(filePath, ios::in | ios::binary);
	int numbersCount = 0;

	inputStream.read(reinterpret_cast<char*>(&numbersCount), sizeof(int));
	int* numbers = new int[numbersCount];
	int* aux = numbers;

	inputStream.read(reinterpret_cast<char*>(numbers), sizeof(int) * numbersCount);
	
	for (int i = 0; i < numbersCount; i++, aux++)
	{
		vector.push_back(*aux);
	}

	delete[] numbers;
}

template <typename T>
void printVector(vector<T> vector)
{
	for (int i = 0; i < vector.size(); i++)
	{
		cout << "[" << i << "]: " << vector[i];
	}
	cout << endl;
}

void writeFileVector(string filePath, vector<int> vector)
{
	ofstream outputStream = ofstream();

	outputStream.open(filePath, ios::out | ios::binary);

	int count = static_cast<int>(vector.size());

	outputStream.write(reinterpret_cast<char*>(&count), sizeof(count));

	outputStream.write(reinterpret_cast<char*>(vector.data()), count * sizeof(int));
}

void readFileVector(string filePath)
{
	ifstream inputStream = ifstream();

	inputStream.open(filePath, ios::in | ios::binary);

	int numbersCount = 0;

	inputStream.read(reinterpret_cast<char*>(&numbersCount), sizeof(int));

	vector<int> numbers(numbersCount);

	inputStream.read(reinterpret_cast<char*>(numbers.data()), sizeof(int) * numbersCount);

	printVector(numbers);
	
}


