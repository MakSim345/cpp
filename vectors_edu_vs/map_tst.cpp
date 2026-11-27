//============================================================
//
// Description:
//============================================================
#include "map_tst.h"
#include <chrono>
#include <iomanip>

using namespace std;

// ----------------------------------------------------------------
// hash_search_test:
//   Fills a vector<int>[20] with fixed values, builds an
//   unordered_map from it, then asks the user for a search target.
//   Runs 1 000 000 search iterations in both the hashmap and the
//   vector and compares the elapsed times.
// ----------------------------------------------------------------
void hash_search_test()
{
    const int TARGET_VECTOR_SIZE   = 20;
    const int ITERATIONS = 1000000;

    // --- build the source vector ---
    vector<int> data(TARGET_VECTOR_SIZE);
    srand(42);                          // fixed seed for reproducibility
    cout << "\n--- hash_search_test ---\n";
    cout << "Vector contents: ";
    for (int i = 0; i < TARGET_VECTOR_SIZE; ++i)
    {
        data[i] = rand() % 200;         // values 0-199
        cout << data[i] << " ";
    }
    cout << "\n";

    // --- build unordered_map  (value -> first index) ---
    unordered_map<int, int> hashmap;
    hashmap.reserve(TARGET_VECTOR_SIZE * 2);      // avoid rehashing
    for (int i = 0; i < TARGET_VECTOR_SIZE; ++i)
    {
        if (hashmap.find(data[i]) == hashmap.end())
            hashmap[data[i]] = i;
    }

    // --- user input ---
    int target = 0;
    cout << "Enter a number to search for: ";
    cin  >> target;

    // ---- HASHMAP search (1M iterations) ----
    using Clock = std::chrono::steady_clock;

    bool foundHash  = false;
    int  foundHashIdx = -1;
    Clock::time_point t0 = Clock::now();
    for (int iter = 0; iter < ITERATIONS; ++iter)
    {
        auto it = hashmap.find(target);
        if (it != hashmap.end())
        {
            foundHash    = true;
            foundHashIdx = it->second;
        }
    }
    Clock::time_point t1 = Clock::now();
    double hashTimeUs = static_cast<double>(
        std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count());

    // ---- VECTOR linear search (1M iterations) ----
    bool foundVec    = false;
    int  foundVecIdx = -1;
    t0 = Clock::now();
    for (int iter = 0; iter < ITERATIONS; ++iter)
    {
        foundVec    = false;
        foundVecIdx = -1;
        for (int i = 0; i < TARGET_VECTOR_SIZE; ++i)
        {
            if (data[i] == target)
            {
                foundVec    = true;
                foundVecIdx = i;
                break;
            }
        }
    }
    t1 = Clock::now();
    double vecTimeUs = static_cast<double>(
        std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count());

    // ---- results ----
    cout << "\n=== Results for target = " << target << " ===";
    if (foundHash)
        cout << "\nHashmap : FOUND at index " << foundHashIdx;
    else
        cout << "\nHashmap : NOT found";

    if (foundVec)
        cout << "\nVector  : FOUND at index " << foundVecIdx;
    else
        cout << "\nVector  : NOT found";

    cout << fixed << setprecision(2);
    cout << "\n\n" << ITERATIONS << " iterations each:";
    cout << "\n  Hashmap search time : " << hashTimeUs  << " us";
    cout << "\n  Vector  search time : " << vecTimeUs   << " us";

    if (vecTimeUs > 0.0)
    {
        double ratio = vecTimeUs / hashTimeUs;
        if (ratio >= 1.0)
            cout << "\n  Hashmap is ~" << ratio << "x FASTER than vector search.";
        else
            cout << "\n  Vector is ~" << (1.0 / ratio)
                 << "x faster (hashmap overhead dominates for this size).";
    }
    cout << "\n\nNote: with only 20 elements the vector scan is very short;\n"
            "unordered_map has fixed per-lookup overhead (hash + bucket\n"
            "resolution) that can outweigh the linear scan at tiny sizes.\n";
}

void smpl_map()
{
    map<string, int> mymap;
    mymap["b"] = 1;
    mymap["a"] = 2;
    mymap["c"] = 5;
    mymap["d"] = 3;

    std::map<string, int>::const_iterator it;

    for(it=mymap.begin(); it!=mymap.end(); ++it)
    {
        std::cout << (it)->first << " = " << (it)->second << std::endl;
    }
}

void map_test()
{
    map<int, string> Employees;
    // Assignment using array index notation
    Employees[5234] = "Mike C.";
    Employees[3374] = "Charlie M.";
    Employees[1923] = "David D.";
    Employees[7582] = "John A.";
    Employees[5328] = "Peter Q.";

    cout << "Employees[3374]=" << Employees[3374] << endl << endl;
    cout << "Map size: " << Employees.size() << endl;

    map<int, string>::iterator ii;

    // for( map<int, string>::iterator ii=Employees.begin(); ii!=Employees.end(); ++ii)
    for(ii = Employees.begin(); ii != Employees.end(); ++ii)
        {
            // cout << (*ii).first << ": " << (*ii).second << endl;
            cout << ii->first << ": " << ii->second << endl;
        }
}
