#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>

using namespace std;

struct Person {
    string name;
    string phone;
    string city;
};


vector<Person> readPhoneBook(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Dosya acilamadi!\n";
        return{};
    }

    vector<Person> book;
    string name, surname, phone, city;

    while (file >> name >> surname >> phone >> city) {
        Person p;
        p.name = name + " " + surname;
        p.phone = phone;
        p.city = city;
        book.push_back(p);
    }
    return book;
}

//insertionSort
void insertionSort(vector<Person>& v) {
    for (int i = 1; i < v.size(); i++) {
        Person key = v[i];
        int j = i - 1;

        while (j >= 0 && v[j].name > key.name) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = key;
    }
}

//insertionSortRange
void insertionSortRange(vector<Person>& v, int left, int right) {
    for (int i = left + 1; i <= right; i++) {
        Person key = v[i];
        int j = i - 1;

        while (j >= left && v[j].name > key.name) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = key;
    }
}

//medianOfThree
int medianOfThree(vector<Person>& v, int left, int right) {
    int mid = (left + right) / 2;

    if (v[left].name > v[mid].name)
        swap(v[left], v[mid]);
    if (v[left].name > v[right].name)
        swap(v[left], v[right]);
    if (v[mid].name > v[right].name)
        swap(v[mid], v[right]);

    // pivot sonda
    swap(v[mid], v[right]);
    return right;
}

//partition
int partition(vector<Person>& v, int left, int right) {
    int pivotIndex = medianOfThree(v, left, right);
    Person pivot = v[pivotIndex];

    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (v[j].name < pivot.name) {
            i++;
            swap(v[i], v[j]);
        }
    }

    swap(v[i + 1], v[right]);
    return i + 1;
}

//quickSort
void quickSort(vector<Person>& v, int left, int right) {
    if (left >= right)
        return;

    // ALT DİZİ KÜÇÜKSE → INSERTION SORT
    if (right - left + 1 < 10) {
        insertionSortRange(v, left, right);
        return;
    }

    int pivot = partition(v, left, right);

    quickSort(v, left, pivot - 1);
    quickSort(v, pivot + 1, right);
}

//mergeInPlace
void mergeInPlace(vector<Person>& v, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (v[i].name <= v[j].name) {
            i++;
        }
        else {
            Person temp = v[j];
            int k = j;

            // Sağa kaydırma
            while (k > i) {
                v[k] = v[k - 1];
                k--;
            }

            v[i] = temp;

            i++;
            mid++;
            j++;
        }
    }
}

//mergeSort (rekürsif)
void mergeSort(vector<Person>& v, int left, int right) {
    if (left >= right)
        return;

    int mid = (left + right) / 2;

    mergeSort(v, left, mid);
    mergeSort(v, mid + 1, right);

    mergeInPlace(v, left, mid, right);
}

void heapify(vector<Person>& v, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && v[left].name > v[largest].name)
        largest = left;

    if (right < n && v[right].name > v[largest].name)
        largest = right;

    if (largest != i) {
        swap(v[i], v[largest]);
        heapify(v, n, largest);
    }
}

//heapSort
void heapSort(vector<Person>& v) {
    int n = v.size();

    // Max-heap oluştur
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(v, n, i);
    }

    // Heap'ten elemanları çıkar
    for (int i = n - 1; i > 0; i--) {
        swap(v[0], v[i]);
        heapify(v, i, 0);
    }
}

//sequentialSearch
vector<Person> sequentialSearch(
    const vector<Person>& v,
    const string& query
) {
    vector<Person> results;

    for (const auto& p : v) {
        if (p.name.find(query) == 0) { // baştan eşleşme
            results.push_back(p);
        }
    }
    return results;
}

int binarySearchFirst(
    const vector<Person>& v,
    const string& query
) {
    int left = 0, right = v.size() - 1;
    int result = -1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (v[mid].name.compare(0, query.size(), query) == 0) {
            result = mid;
            right = mid - 1; // ilk eşleşeni bul
        }
        else if (v[mid].name < query) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return result;
}
//tüm sonuçları bul
vector<Person> binarySearchAll(
    const vector<Person>& v,
    const string& query
) {
    vector<Person> results;

    int index = binarySearchFirst(v, query);
    if (index == -1)
        return results;

    // Sağa doğru
    int i = index;
    while (i < v.size() &&
        v[i].name.compare(0, query.size(), query) == 0) {
        results.push_back(v[i]);
        i++;
    }

    return results;
}


int main() {

    cout << "==================================================\n";
    cout << "PhoneBook Sorting and Searching Performance Test\n";
    cout << "==================================================\n\n";

    string filename;
    cout << "Dosya adini girin: ";
    cin >> filename;

    //dosya okuma
    vector<Person> phonebook = readPhoneBook(filename);
    cout << "Okunan kisi sayisi: " << phonebook.size() << endl;

    //4 kopya oluştur
    vector<Person> vInsertion = phonebook;
    vector<Person> vQuick = phonebook;
    vector<Person> vMerge = phonebook;
    vector<Person> vHeap = phonebook;

    cout << "------------------ Sorting ------------------\n";

    //insertionSort + süre ölçümü
    auto start = chrono::high_resolution_clock::now();
    insertionSort(vInsertion);
    auto end = chrono::high_resolution_clock::now();

    long long insertionTime =
        chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    cout << "Insertion Sort Zamani: "
        << insertionTime << " Nanoseconds\n";

    //quicksort + süre ölçümü
    auto startQ = chrono::high_resolution_clock::now();
    quickSort(vQuick, 0, vQuick.size() - 1);
    auto endQ = chrono::high_resolution_clock::now();

    long long quickTime =
        chrono::duration_cast<chrono::nanoseconds>(endQ - startQ).count();

    cout << "Quick Sort Zamani: "
        << quickTime << " Nanoseconds\n";

    //mergeSort+ süre ölçümü
    auto startM = chrono::high_resolution_clock::now();
    mergeSort(vMerge, 0, vMerge.size() - 1);
    auto endM = chrono::high_resolution_clock::now();

    long long mergeTime =
        chrono::duration_cast<chrono::nanoseconds>(endM - startM).count();

    cout << "Merge Sort Zamani: "
        << mergeTime << " Nanoseconds\n";

    //heapSort+ süre ölçümü     
    auto startH = chrono::high_resolution_clock::now();
    heapSort(vHeap);
    auto endH = chrono::high_resolution_clock::now();

    long long heapTime =
        chrono::duration_cast<chrono::nanoseconds>(endH - startH).count();

    cout << "Heap Sort Zamani: "
        << heapTime << " Nanoseconds\n\n";

    cout << "------------------ Searching ------------------\n";

    string query;
    cout << "Lutfen sorgulanacak kelimeyi girin: ";
    cin.ignore();
    getline(cin, query);

    //binary search zaman ölçümü
    auto startB = chrono::high_resolution_clock::now();
    vector<Person> binResults = binarySearchAll(vQuick, query);
    auto endB = chrono::high_resolution_clock::now();

    long long binaryTime =
        chrono::duration_cast<chrono::nanoseconds>(endB - startB).count();

    // Sequential Search Zamanı 
    auto startS = chrono::high_resolution_clock::now();
    vector<Person> seqResults = sequentialSearch(vQuick, query);
    auto endS = chrono::high_resolution_clock::now();

    long long seqTime =
        chrono::duration_cast<chrono::nanoseconds>(endS - startS).count();

    //arama sonuçlarını yazdırma

    cout << "\nBinary Search Sonucu\n";
    cout << "-------------------\n";

    if (binResults.empty()) {
        cout << query << " veri setinde mevcut degildir.\n";
    }
    else {
        for (const auto& p : binResults) {
            cout << p.name << " " << p.phone << " " << p.city << endl;
        }
    }

    cout << "Binary Search Zamani: "
        << binaryTime << " Nanoseconds\n";


    cout << "\nSequential Search Sonucu\n";
    cout << "-----------------------\n";

    if (seqResults.empty()) {
        cout << query << " veri setinde mevcut degildir.\n";
    }
    else {
        for (const auto& p : seqResults) {
            cout << p.name << " " << p.phone << " " << p.city << endl;
        }
    }

    cout << "Sequential Search Zamani: "
        << seqTime << " Nanoseconds\n\n";


    //SpeeedUp (arama)
    double searchSpeedUp = (double)seqTime / binaryTime;
    cout << "(Sequential Search / Binary Search) SpeedUp = "
        << searchSpeedUp << endl;

    cout << "\nSiralama Algoritmalari Arasinda Hizlanma Orani\n";
    cout << "======================================\n";

    cout << "(Insertion Sort / Quick Sort) SpeedUp = "
        << (double)insertionTime / quickTime << endl;

    cout << "(Merge Sort / Quick Sort) SpeedUp = "
        << (double)mergeTime / quickTime << endl;

    cout << "(Heap Sort / Quick Sort) SpeedUp = "
        << (double)heapTime / quickTime << endl;


    return 0;
}
