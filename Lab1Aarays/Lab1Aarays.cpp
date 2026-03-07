#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <ctime>
#include <cstdlib>

using namespace std;

/* ===================== ДОПОМІЖНІ ФУНКЦІЇ ===================== */

void printVector(const vector<int>& v)
{
    for (int x : v) cout << x << " ";
    cout << endl;
}

vector<int> inputArray()
{
    int size;
    cout << "Enter size: ";
    cin >> size;

    vector<int> arr(size);
    for (int i = 0; i < size; i++)
    {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }
    return arr;
}

vector<int> randomArray()
{
    int size, left, right;
    cout << "Enter size: ";
    cin >> size;
    cout << "Enter min random value: ";
    cin >> left;
    cout << "Enter max random value: ";
    cin >> right;

    vector<int> arr(size);
    for (int& x : arr)
        x = left + rand() % (right - left + 1);

    return arr;
}

void writeTextFile(const string& filename, const vector<int>& arr)
{
    ofstream fout(filename);
    if (!fout)
    {
        cout << "File open error: " << filename << endl;
        return;
    }

    fout << arr.size() << endl;
    for (int x : arr) fout << x << " ";
}

void writeBinaryFile(const string& filename, const vector<int>& arr)
{
    ofstream fout(filename, ios::binary);
    if (!fout)
    {
        cout << "File open error: " << filename << endl;
        return;
    }

    int size = (int)arr.size();
    fout.write((char*)&size, sizeof(size));
    fout.write((char*)arr.data(), sizeof(int) * size);
}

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
    data.resize(size);

    for (int i = 0; i < size; i++)
        fin >> data[i];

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
    fin.read((char*)data.data(), sizeof(int) * size);

    return data;
}

/* ===================== 3.1 ===================== */

void task31()
{
    vector<int> arr = inputArray();

    cout << "Array: ";
    printVector(arr);

    writeTextFile("array_text.txt", arr);
    cout << "Saved to array_text.txt\n";
}

/* ===================== 3.2 ===================== */

void task32()
{
    vector<int> arr = randomArray();

    cout << "Random array: ";
    printVector(arr);

    writeBinaryFile("array_binary.bin", arr);
    cout << "Saved to array_binary.bin\n";
}

/* ===================== СТВОРЕННЯ ВХІДНИХ ФАЙЛІВ ===================== */

void createDemoFiles()
{
    ofstream("task1_input.txt") << 10 << endl << "5 12 18 7 25 3 11 9 30 4" << endl;
    ofstream("task2_input.txt") << 10 << endl << "8 4 2 2 15 1 3 20 0 7" << endl << "10 12" << endl;
    ofstream("task3_input.txt") << 6 << endl << "1 2 3 4 5 6" << endl << 7 << endl << "4 5 6 7 8 9 10" << endl;

    cout << "Demo files created:\n";
    cout << "task1_input.txt\n";
    cout << "task2_input.txt\n";
    cout << "task3_input.txt\n";
}

/* ===================== 3.3.1 ===================== */

void solveTask1FromFile(const string& inputFile, const string& outputFile)
{
    ifstream fin(inputFile);
    if (!fin)
    {
        cout << "Cannot open " << inputFile << endl;
        return;
    }

    int n;
    fin >> n;
    vector<int> A(n), B;

    for (int i = 0; i < n; i++) fin >> A[i];
    for (int x : A)
        if (x > 10) B.push_back(x);

    ofstream fout(outputFile);
    fout << B.size() << endl;
    for (int x : B) fout << x << " ";

    cout << "\nTask 1\nA: ";
    printVector(A);
    cout << "B (>10): ";
    printVector(B);
    cout << "Saved to " << outputFile << endl;
}

/* ===================== 3.3.2 ===================== */

void solveTask2FromFile(const string& inputFile, const string& outputFile)
{
    ifstream fin(inputFile);
    if (!fin)
    {
        cout << "Cannot open " << inputFile << endl;
        return;
    }

    int n, T1, T2;
    fin >> n;
    vector<int> A(n);
    for (int i = 0; i < n; i++) fin >> A[i];
    fin >> T1 >> T2;

    cout << "\nTask 2\nArray: ";
    printVector(A);
    cout << "T1 = " << T1 << ", T2 = " << T2 << endl;

    ofstream fout(outputFile);

    int firstGreaterT2 = -1;
    for (int i = 0; i < n; i++)
    {
        if (A[i] > T2)
        {
            firstGreaterT2 = i;
            break;
        }
    }

    if (firstGreaterT2 == -1)
    {
        cout << "No element greater than T2\n";
        fout << "No element greater than T2\n";
        return;
    }

    int minValue = 0, lastMinIndex = -1;
    bool found = false;

    for (int i = 0; i < firstGreaterT2; i++)
    {
        if (A[i] < T1)
        {
            if (!found || A[i] <= minValue)
            {
                if (!found || A[i] < minValue)
                    minValue = A[i];
                lastMinIndex = i;
                found = true;
            }
        }
    }

    if (!found)
    {
        cout << "No elements < T1 before first element > T2\n";
        fout << "No elements < T1 before first element > T2\n";
        return;
    }

    cout << "First element > T2 index: " << firstGreaterT2 << endl;
    cout << "Last minimal element value: " << minValue << endl;
    cout << "Its index: " << lastMinIndex << endl;

    fout << "First element > T2 index: " << firstGreaterT2 << endl;
    fout << "Last minimal element value: " << minValue << endl;
    fout << "Its index: " << lastMinIndex << endl;
}

/* ===================== 3.3.3 ===================== */

void solveTask3FromFile(const string& inputFile, const string& outputFile)
{
    ifstream fin(inputFile);
    if (!fin)
    {
        cout << "Cannot open " << inputFile << endl;
        return;
    }

    int n1, n2;
    fin >> n1;
    vector<int> X(n1);
    for (int i = 0; i < n1; i++) fin >> X[i];

    fin >> n2;
    vector<int> Y(n2);
    for (int i = 0; i < n2; i++) fin >> Y[i];

    set<int> unionSet(X.begin(), X.end());
    unionSet.insert(Y.begin(), Y.end());

    long long sum = 0, product = 1;

    ofstream fout(outputFile);

    cout << "\nTask 3\nX: ";
    printVector(X);
    cout << "Y: ";
    printVector(Y);

    cout << "Union: ";
    fout << "Union: ";

    for (int x : unionSet)
    {
        cout << x << " ";
        fout << x << " ";
        sum += x;
        product *= x;
    }

    cout << endl;
    fout << endl;
    cout << "Sum: " << sum << endl;
    cout << "Product: " << product << endl;

    fout << "Sum: " << sum << endl;
    fout << "Product: " << product << endl;
}

/* ===================== 3.4 ===================== */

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
        case 1: task31(); break;
        case 2: task32(); break;
        case 3: createDemoFiles(); break;
        case 4: solveTask1FromFile("task1_input.txt", "task1_output.txt"); break;
        case 5: solveTask2FromFile("task2_input.txt", "task2_output.txt"); break; 
        case 6: solveTask3FromFile("task3_input.txt", "task3_output.txt"); break;
        case 7: task34(); break;
        case 0: cout << "Exit...\n"; break;
        default: cout << "Wrong menu item\n";
        }

        if (choice != 0) system("pause");

    } while (choice != 0);

    return 0;
}