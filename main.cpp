#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <algorithm>
#include <iomanip>
#include <fstream>
#include <cmath>

using namespace std;

// Koşucu (Runner) veri yapısı
struct Runner {
    int id;             // Kayıt numarası (kararlılık kontrolü için)
    string name;        // Koşucu adı
    int finishTimeSec;  // Bitiş süresi (saniye) - sıralama anahtarı
};

// Performans ve istatistik metrikleri
struct Metrics {
    long long mergeCount = 0;      // Birleştirme (merge) işlemi sayısı
    int maxCallDepth = 0;          // Maksimum özyineleme derinliği
    size_t extraMemoryBytes = 0;   // Kullanılan ek bellek (byte)
    double durationMs = 0.0;       // Çalışma süresi (milisaniye)
};

// İki alt diziyi kararlı şekilde birleştiren yardımcı fonksiyon
void merge(vector<Runner>& arr, vector<Runner>& temp, int left, int mid, int right, Metrics& m) {
    m.mergeCount++;
    int i = left;
    int j = mid + 1;
    int k = left;

    // Kararlılık için <= kullanıyoruz: eşit sürede soldaki (önceki kayıt) önce gelir
    while (i <= mid && j <= right) {
        if (arr[i].finishTimeSec <= arr[j].finishTimeSec) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }
    for (int p = left; p <= right; p++) {
        arr[p] = temp[p];
    }
}

// 1. Özyinelemeli (Top-Down) Merge Sort
void topDownHelper(vector<Runner>& arr, vector<Runner>& temp, int left, int right, int depth, Metrics& m) {
    if (depth > m.maxCallDepth) {
        m.maxCallDepth = depth;
    }
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    topDownHelper(arr, temp, left, mid, depth + 1, m);
    topDownHelper(arr, temp, mid + 1, right, depth + 1, m);
    merge(arr, temp, left, mid, right, m);
}

Metrics topDownMergeSort(vector<Runner>& arr) {
    Metrics m;
    if (arr.size() <= 1) return m;

    auto start = chrono::high_resolution_clock::now();
    vector<Runner> temp(arr.size());
    // Ek bellek: geçici dizi + çağrı yığını (yaklaşık)
    m.extraMemoryBytes = temp.size() * sizeof(Runner);

    topDownHelper(arr, temp, 0, static_cast<int>(arr.size()) - 1, 1, m);
    auto end = chrono::high_resolution_clock::now();

    m.durationMs = chrono::duration<double, milli>(end - start).count();
    return m;
}

// 2. İteratif (Bottom-Up) Merge Sort
Metrics bottomUpMergeSort(vector<Runner>& arr) {
    Metrics m;
    int n = static_cast<int>(arr.size());
    if (n <= 1) return m;

    auto start = chrono::high_resolution_clock::now();
    vector<Runner> temp(n);
    m.extraMemoryBytes = temp.size() * sizeof(Runner);
    m.maxCallDepth = 1; // Özyineleme yok

    for (int width = 1; width < n; width *= 2) {
        for (int left = 0; left < n; left += 2 * width) {
            int mid = min(left + width - 1, n - 1);
            int right = min(left + 2 * width - 1, n - 1);
            if (mid < right) {
                merge(arr, temp, left, mid, right, m);
            }
        }
    }
    auto end = chrono::high_resolution_clock::now();

    m.durationMs = chrono::duration<double, milli>(end - start).count();
    return m;
}

// Dizinin sıralı ve kararlı olup olmadığını kontrol eder
bool isSortedAndStable(const vector<Runner>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i - 1].finishTimeSec > arr[i].finishTimeSec) {
            return false; // Sıralama hatası
        }
        if (arr[i - 1].finishTimeSec == arr[i].finishTimeSec && arr[i - 1].id > arr[i].id) {
            return false; // Kararlılık bozuldu!
        }
    }
    return true;
}

// Sentetik maraton verisi üretici
vector<Runner> generateMarathonData(int count, int seed = 42, bool heavyTies = false) {
    vector<Runner> data;
    data.reserve(count);
    mt19937 rng(seed);
    // Aynı saniyede bitiren koşucu olasılığını artırmak için dar aralık
    int minTime = 7200; // 2 saat
    int maxTime = heavyTies ? 7210 : (7200 + max(10, count / 5));
    uniform_int_distribution<int> dist(minTime, maxTime);

    for (int i = 1; i <= count; i++) {
        data.push_back({i, "Kosucu_" + to_string(i), dist(rng)});
    }
    return data;
}

// Medyan hesaplama yardımcı fonksiyonu
double calculateMedian(vector<double>& vals) {
    sort(vals.begin(), vals.end());
    size_t n = vals.size();
    if (n % 2 == 0) return (vals[n / 2 - 1] + vals[n / 2]) / 2.0;
    return vals[n / 2];
}

// 10 test senaryosunu çalıştırır
void runTests() {
    cout << "\n=== TEST SENARYOLARI (10 ADET) ===\n";
    auto check = [](const string& id, const string& desc, vector<Runner> input) {
        vector<Runner> td = input;
        vector<Runner> bu = input;
        topDownMergeSort(td);
        bottomUpMergeSort(bu);
        bool okTD = isSortedAndStable(td);
        bool okBU = isSortedAndStable(bu);
        bool same = (td.size() == bu.size());
        if (same) {
            for (size_t i = 0; i < td.size(); i++) {
                if (td[i].id != bu[i].id || td[i].finishTimeSec != bu[i].finishTimeSec) {
                    same = false;
                    break;
                }
            }
        }
        cout << id << " | " << left << setw(38) << desc
             << " | TD: " << (okTD ? "Gecti" : "Kaldi")
             << " | BU: " << (okBU ? "Gecti" : "Kaldi")
             << " | Esitlik: " << (same ? "Evet" : "Hayir") << "\n";
    };

    check("T-01", "Normal rastgele maraton (20 kisi)", generateMarathonData(20, 1));
    check("T-02", "Bos liste (N=0)", {});
    check("T-03", "Tek kosucu (N=1)", {{1, "Ali", 9500}});
    check("T-04", "Iki kosucu ters sirali", {{1, "A", 10000}, {2, "B", 9000}});
    check("T-05", "Iki kosucu esit sure (kararlilik)", {{1, "A", 9000}, {2, "B", 9000}});
    check("T-06", "Tum kosucular ayni surede (N=50)", vector<Runner>(50, {0, "", 8000}));
    for (int i = 0; i < 0; i++) {} // Sadece id duzeltme asagida
    {
        vector<Runner> allSame;
        for (int i = 1; i <= 50; i++) allSame.push_back({i, "K" + to_string(i), 8000});
        check("T-06", "Tum kosucular ayni surede (N=50)", allSame);
    }
    {
        vector<Runner> sortedData;
        for (int i = 1; i <= 100; i++) sortedData.push_back({i, "K" + to_string(i), 7200 + i * 5});
        check("T-07", "Onceden sirali veri (N=100)", sortedData);
    }
    {
        vector<Runner> revData;
        for (int i = 1; i <= 100; i++) revData.push_back({i, "K" + to_string(i), 10000 - i * 5});
        check("T-08", "Ters sirali veri (N=100)", revData);
    }
    check("T-09", "Yogun esit anahtarlar (N=500)", generateMarathonData(500, 99, true));
    check("T-10", "Buyuk maraton (N=10000)", generateMarathonData(10000, 77, false));
}

// Performans kıyaslaması (en az 5 tekrarlı medyan ölçümü)
void runBenchmark() {
    vector<int> sizes = {500, 5000, 50000};
    const int runs = 5;

    cout << "\n=== PERFORMANS KIYASLAMASI (5 Tekrar Medyan) ===\n";
    cout << left << setw(10) << "Boyut(N)"
         << setw(14) << "Yontem"
         << setw(15) << "Medyan(ms)"
         << setw(15) << "Birlestirme"
         << setw(15) << "Max Derinlik"
         << setw(15) << "Ek Bellek(KB)" << "\n";
    cout << string(84, '-') << "\n";

    for (int n : sizes) {
        vector<Runner> base = generateMarathonData(n, 42, false);
        vector<double> tdTimes, buTimes;
        Metrics tdLast, buLast;

        for (int r = 0; r < runs; r++) {
            vector<Runner> tdData = base;
            vector<Runner> buData = base;
            tdLast = topDownMergeSort(tdData);
            buLast = bottomUpMergeSort(buData);
            tdTimes.push_back(tdLast.durationMs);
            buTimes.push_back(buLast.durationMs);
        }

        cout << left << setw(10) << n
             << setw(14) << "Top-Down"
             << setw(15) << fixed << setprecision(3) << calculateMedian(tdTimes)
             << setw(15) << tdLast.mergeCount
             << setw(15) << tdLast.maxCallDepth
             << setw(15) << (tdLast.extraMemoryBytes / 1024.0) << "\n";

        cout << left << setw(10) << n
             << setw(14) << "Bottom-Up"
             << setw(15) << fixed << setprecision(3) << calculateMedian(buTimes)
             << setw(15) << buLast.mergeCount
             << setw(15) << buLast.maxCallDepth
             << setw(15) << (buLast.extraMemoryBytes / 1024.0) << "\n";
        cout << string(84, '-') << "\n";
    }
}

void showSampleDemo() {
    vector<Runner> sample = {
        {101, "Ahmet", 9420},
        {102, "Zeynep", 9415},
        {103, "Mehmet", 9420},
        {104, "Elif", 9415},
        {105, "Can", 9410}
    };
    cout << "\n=== ORNEK MARATON DEMO (Girdi) ===\n";
    for (const auto& r : sample) {
        cout << "Kayit No: " << r.id << " | " << setw(8) << r.name << " | Sure: " << r.finishTimeSec << " sn\n";
    }
    vector<Runner> td = sample;
    vector<Runner> bu = sample;
    topDownMergeSort(td);
    bottomUpMergeSort(bu);

    cout << "\n=== SIRALANMIS CIKTI (Kararli) ===\n";
    for (const auto& r : td) {
        cout << "Kayit No: " << r.id << " | " << setw(8) << r.name << " | Sure: " << r.finishTimeSec << " sn\n";
    }
    cout << "Kararlilik kontrolu (TD & BU): "
         << (isSortedAndStable(td) && isSortedAndStable(bu) ? "BASARILI (Esit surelerde kayit no sirasi korundu)" : "HATALI") << "\n";
}

int main() {
    int choice;
    do {
        cout << "\n=== BLM203-38: MARATON KARARLI SIRALAMA (MERGE SORT) ===\n";
        cout << "1. Ornek Maraton Demo (Kararlilik gosterimi)\n";
        cout << "2. 10 Test Senaryosunu Calistir\n";
        cout << "3. Performans Kiyasi (500, 5000, 50000 - 5 tekrar)\n";
        cout << "0. Cikis\n";
        cout << "Seciminiz: ";
        if (!(cin >> choice)) break;

        if (choice == 1) showSampleDemo();
        else if (choice == 2) runTests();
        else if (choice == 3) runBenchmark();
    } while (choice != 0);

    return 0;
}
