// Lab1Aarays.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <ctime>
#include <cstdlib>

using namespace std;

/* ===================== ДОПОМІЖНІ ФУНКЦІЇ ===================== */

void printArray(int* arr, int size)
{
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void printVector(const vector<int>& v)
{
    for (int x : v)
        cout << x << " ";
    cout << endl;
}

/* ===================== 3.1 ===================== */
/* Введення масиву з консолі і запис у текстовий файл */

void inputArray(int*& arr, int& size)
{
    cout << "Enter size: ";
    cin >> size;

    arr = new int[size];

    for (int i = 0; i < size; i++)
    {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }
}

void writeTextFile(const string& filename, int* arr, int size)
{
    ofstream fout(filename);

    if (!fout)
    {
        cout << "File open error: " << filename << endl;
        return;
    }

    fout << size << endl;
    for (int i = 0; i < size; i++)
        fout << arr[i] << " ";

    fout.close();
}

void task31()
{
    int* arr = nullptr;
    int size = 0;

    inputArray(arr, size);

    cout << "Array: ";
    printArray(arr, size);

    writeTextFile("array_text.txt", arr, size);

    cout << "Saved to array_text.txt\n";

    delete[] arr;
}

/* ===================== 3.2 ===================== */
/* Введення розміру, випадковий масив, запис у бінарний файл */

void randomArray(int*& arr, int& size)
{
    cout << "Enter size: ";
    cin >> size;

    arr = new int[size];

    int left, right;
    cout << "Enter min random value: ";
    cin >> left;
    cout << "Enter max random value: ";
    cin >> right;

    for (int i = 0; i < size; i++)
        arr[i] = left + rand() % (right - left + 1);
}

void writeBinaryFile(const string& filename, int* arr, int size)
{
    ofstream fout(filename, ios::binary);

    if (!fout)
    {
        cout << "File open error: " << filename << endl;
        return;
    }

    fout.write((char*)&size, sizeof(size));
    fout.write((char*)arr, sizeof(int) * size);

    fout.close();
}

void task32()
{
    int* arr = nullptr;
    int size = 0;

    randomArray(arr, size);

    cout << "Random array: ";
    printArray(arr, size);

    writeBinaryFile("array_binary.bin", arr, size);

    cout << "Saved to array_binary.bin\n";

    delete[] arr;
}

/* ===================== СТВОРЕННЯ ВХІДНИХ ФАЙЛІВ ===================== */

void createDemoFiles()
{
    ofstream f1("task1_input.txt");
    f1 << 10 << endl;
    f1 << "5 12 18 7 25 3 11 9 30 4" << endl;
    f1.close();

    ofstream f2("task2_input.txt");
    f2 << 10 << endl;
    f2 << "8 4 2 2 15 1 3 20 0 7" << endl;
    f2 << "10 12" << endl;
    f2.close();

    ofstream f3("task3_input.txt");
    f3 << 6 << endl;
    f3 << "1 2 3 4 5 6" << endl;
    f3 << 7 << endl;
    f3 << "4 5 6 7 8 9 10" << endl;
    f3.close();

    cout << "Demo files created:\n";
    cout << "task1_input.txt\n";
    cout << "task2_input.txt\n";
    cout << "task3_input.txt\n";
}

/* ===================== 3.3 - ЗАДАЧА 1 ===================== */
/* З масиву A побудувати масив B з елементів > 10 */

void solveTask1FromFile(const string& inputFile, const string& outputFile)
{
    ifstream fin(inputFile);
    if (!fin)
    {
        cout << "Cannot open " << inputFile << endl;
        return;
    }

    int N;
    fin >> N;

    int* A = new int[N];
    for (int i = 0; i < N; i++)
        fin >> A[i];

    fin.close();

    int count = 0;
    for (int i = 0; i < N; i++)
        if (A[i] > 10)
            count++;

    int* B = new int[count];
    int j = 0;
    for (int i = 0; i < N; i++)
    {
        if (A[i] > 10)
            B[j++] = A[i];
    }

    ofstream fout(outputFile);
    fout << count << endl;
    for (int i = 0; i < count; i++)
        fout << B[i] << " ";
    fout.close();

    cout << "\nTask 1\n";
    cout << "A: ";
    printArray(A, N);

    cout << "B (>10): ";
    printArray(B, count);

    cout << "Saved to " << outputFile << endl;

    delete[] A;
    delete[] B;
}/* ===================== 3.3 - ЗАДАЧА 2 ===================== */
/* Знайти номер останнього мінімального елемента серед елементів,
   менших T1 і розташованих до першого елемента, більшого T2 */

void solveTask2FromFile(const string& inputFile, const string& outputFile)
{
    ifstream fin(inputFile);
    if (!fin)
    {
        cout << "Cannot open " << inputFile << endl;
        return;
    }

    int N;
    fin >> N;

    int* A = new int[N];
    for (int i = 0; i < N; i++)
        fin >> A[i];

    int T1, T2;
    fin >> T1 >> T2;
    fin.close();

    int firstGreaterT2 = -1;
    for (int i = 0; i < N; i++)
    {
        if (A[i] > T2)
        {
            firstGreaterT2 = i;
            break;
        }
    }

    ofstream fout(outputFile);

    cout << "\nTask 2\n";
    cout << "Array: ";
    printArray(A, N);
    cout << "T1 = " << T1 << ", T2 = " << T2 << endl;

    if (firstGreaterT2 == -1)
    {
        cout << "No element greater than T2\n";
        fout << "No element greater than T2\n";
        fout.close();
        delete[] A;
        return;
    }

    bool found = false;
    int minValue = 0;

    for (int i = 0; i < firstGreaterT2; i++)
    {
        if (A[i] < T1)
        {
            minValue = A[i];
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "No elements < T1 before first element > T2\n";
        fout << "No elements < T1 before first element > T2\n";
        fout.close();
        delete[] A;
        return;
    }

    for (int i = 0; i < firstGreaterT2; i++)
    {
        if (A[i] < T1 && A[i] < minValue)
            minValue = A[i];
    }

    int lastMinIndex = -1;
    for (int i = 0; i < firstGreaterT2; i++)
    {
        if (A[i] < T1 && A[i] == minValue)
            lastMinIndex = i;
    }

    cout << "First element > T2 index: " << firstGreaterT2 << endl;
    cout << "Last minimal element value: " << minValue << endl;
    cout << "Its index: " << lastMinIndex << endl;

    fout << "First element > T2 index: " << firstGreaterT2 << endl;
    fout << "Last minimal element value: " << minValue << endl;
    fout << "Its index: " << lastMinIndex << endl;
    fout.close();

    delete[] A;
}

/* ===================== 3.3 - ЗАДАЧА 3 ===================== */
/* Об’єднання двох масивів без повторів, сума і добуток */

void solveTask3FromFile(const string& inputFile, const string& outputFile)
{
    ifstream fin(inputFile);
    if (!fin)
    {
        cout << "Cannot open " << inputFile << endl;
        return;
    }

    int n1;
    fin >> n1;

    int* X = new int[n1];
    for (int i = 0; i < n1; i++)
        fin >> X[i];

    int n2;
    fin >> n2;

    int* Y = new int[n2];
    for (int i = 0; i < n2; i++)
        fin >> Y[i];

    fin.close();

    set<int> unionSet;

    for (int i = 0; i < n1; i++)
        unionSet.insert(X[i]);

    for (int i = 0; i < n2; i++)
        unionSet.insert(Y[i]);

    long long sum = 0;
    long long product = 1;

    ofstream fout(outputFile);

    cout << "\nTask 3\n";
    cout << "X: ";
    printArray(X, n1);
    cout << "Y: ";
    printArray(Y, n2);

    cout << "Union: ";
    fout << "Union: ";

    for (int val : unionSet)
    {
        cout << val << " ";
        fout << val << " ";
        sum += val;
        product *= val;
    }

    cout << endl;
    fout << endl;

    cout << "Sum: " << sum << endl;
    cout << "Product: " << product << endl;

    fout << "Sum: " << sum << endl;
    fout << "Product: " << product << endl;

    fout.close();

    delete[] X;
    delete[] Y;
}

/* ===================== 3.4 ===================== */
/* Читання з файлу у vector */

vector<int> readTextToVector(const string& filename)
{
    ifstream fin(filename);
    vector<int> data;

    if (!fin)
    {
        cout << "Cannot open " << filename << endl;
        return data;
    }

    int size;
    fin >> size;

    for (int i = 0; i < size; i++)
    {
        int x;
        fin >> x;
        data.push_back(x);
    }

    fin.close();
    return data;
}

vector<int> readBinaryToVector(const string& filename)
{
    ifstream fin(filename, ios::binary);
    vector<int> data;

    if (!fin)
    {
        cout << "Cannot open " << filename << endl;
        return data;
    }

    int size;
    fin.read((char*)&size, sizeof(size));

    data.resize(size);
    fin.read((char*)&data[0], sizeof(int) * size);

    fin.close();
    return data;
}

void task34()
{
    cout << "\nTask 3.4\n";

    vector<int> textData = readTextToVector("array_text.txt");
    cout << "Vector from text file:\n";
    printVector(textData);

    vector<int> binData = readBinaryToVector("array_binary.bin");
    cout << "Vector from binary file:\n";
    printVector(binData);
}

/* ===================== МЕНЮ ===================== */

void showMenu()
{
    cout << "\n=========== MENU ===========\n";
    cout << "1. Task 3.1 - input array and save to text file\n";
    cout << "2. Task 3.2 - random array and save to binary file\n";
    cout << "3. Create demo input files for tasks 1, 2, 3\n";
    cout << "4. Task 3.3.1 - build array B from elements > 10\n";
    cout << "5. Task 3.3.2 - find last minimal element index\n";
    cout << "6. Task 3.3.3 - union of two arrays, sum, product\n";
    cout << "7. Task 3.4 - read files into vector\n";
    cout << "0. Exit\n";
    cout << "Choose: ";
}

int main()
{
    srand((unsigned)time(NULL));

    int choice;

    do
    {
        showMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            task31();
            system("pause");
            break;

        case 2:
            task32();
            system("pause");
            break;

        case 3:
            createDemoFiles();
            system("pause");
            break;

        case 4:
            solveTask1FromFile("task1_input.txt", "task1_output.txt");
            system("pause");
            break;

        case 5:
            solveTask2FromFile("task2_input.txt", "task2_output.txt");
            system("pause");
            break;

        case 6:
            solveTask3FromFile("task3_input.txt", "task3_output.txt");
            system("pause");
            break;

        case 7:
            task34();
            system("pause");
            break;

        case 0:
            cout << "Exit...\n";
            break;

        default:
            cout << "Wrong menu item\n";
            system("pause");
        }

    } while (choice != 0);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
