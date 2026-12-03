#include <iostream>
#include <cstdlib>
#include <cassert>
#include <ctime>
// functions 
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void test_at_least_two_alive(void);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void test_Charlie_shoots(void);
void Aaron_shoots1(bool& B_alive, bool& C_alive);
void test_Aaron_shoots1(void);
void Bob_shoots(bool& A_alive, bool& C_alive);
void test_Bob_shoots(void);
void Aaron_shoots2(bool& B_alive, bool& C_alive);
void test_Aaron_shoots2(void);
void run_strategy1_simulation(int& aaron_wins, int& bob_wins,int& charlie_wins);
void run_strategy2_simulation(int& aaron_wins, int& bob_wins,int& charlie_wins);

using namespace std;

/*
Hey Eric, just make sure to include the prototypes for Bob_shoots, Aaron_shoots2, 
test_Bob_shoots, test_Aaron_shoots2, and run_strategy2_simulation at the top of this file.

Also make sure srand(time(0)); is called right at the beginning so the random simulations 
produce random results on the Jenkins server, don't want Charlie(The goat) winning every time.

Once everything else is done, ensure Strategy 2 yields a higher win percentage for Aaron than 
Strategy 1. When our parts are combined it should be fine.

Have a good one! Just add your stuff here.

*/

//Everything from this point until specified is Brooks' part of the assignment.

// Constants required by the rubric (Like total runs and accuracies.)
const int TOTAL_RUNS = 10000;
const int AARON_ACCURACY = 33; // 1/3 probability (~33%)
const int BOB_ACCURACY = 50;   // 1/2 probability (50%)
const int CHARLIE_ACCURACY = 100; // 1/1 probability (100%) 
// Not including a var for Charlie since he is ELITE and never misses. The goat.



// ==========================================
// ==========================================
// checks if two are still alive 
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {

    return (A_alive && B_alive) || (A_alive && C_alive) || (B_alive && C_alive);
}

// test at_least_two_alive function
void test_at_least_two_alive(void) {
    cout << "Unit Testing 1: Function at_least_two_alive()\n";
    cout << "\tCase 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "\tCase passed ...\n";

    cout<< "End of test \n";
}

// ==========================================
// ==========================================

// Charlie the tom brady level equvalent  
void Charlie_shoots(bool& A_alive, bool& B_alive) {
    // Charlie targets the most accurate shooter still alive.
    // Bob is 50% accurate, Aaron is 33%. So Charlie shoots at Bob if alive.
    if (B_alive) {
        cout << "\t\tCharlie is shooting at Bob\n";
        B_alive = false; // Charlie never misses
        cout << "\t\tBob is dead.\n";
    } else if (A_alive) {
        // If Bob is dead, Charlie targets Aaron
        cout << "\t\tCharlie is shooting at Aaron\n";
        A_alive = false; 
        cout << "\t\tAaron is dead.\n";
    }
}

void test_Charlie_shoots(void) {
   cout << "\nUnit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";

    bool a_alive = true, b_alive = true;

    cout << "\tCase 1: Aaron alive, Bob alive\n";
    Charlie_shoots(a_alive, b_alive);
    assert(a_alive == true && b_alive == false);

    a_alive = false;
    b_alive = true;
    cout << "\tCase 2: Aaron dead, Bob alive\n";
    Charlie_shoots(a_alive, b_alive);
    assert(a_alive == false && b_alive == false);

    a_alive = true;
    b_alive = false;
    cout << "\tCase 3: Aaron alive, Bob dead\n";
    Charlie_shoots(a_alive, b_alive);
    assert(a_alive == false && b_alive == false);

    cout<< "End of test \n";}

// ==========================================
// ==========================================


// aaron shoots with 33% accuracy
void Aaron_shoots1(bool& B_alive, bool& C_alive){
if(C_alive){
    cout << "\t\tAaron is shooting at Charlie\n";
    int shoot_result = rand() % 100;
    if (shoot_result < AARON_ACCURACY) { 
        C_alive = false;
        cout << "\t\tCharlie is dead.\n";
    } else {
        cout << "\t\tAaron missed\n";
}
}
else if(B_alive){
    cout << "\t\tAaron is shooting at Bob\n";
    int shoot_result = rand() % 100;
    if (shoot_result < AARON_ACCURACY) { 
        B_alive = false;
        cout << "\t\tBob is dead.\n";
    } else {
        cout << "\t\tAaron missed\n";
}
}
}

void test_Aaron_shoots1(void) {
     cout << "\nUnit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";

    bool b_alive = true, c_alive = true;

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    Aaron_shoots1(b_alive, c_alive);
    assert(b_alive == true);

    b_alive = false;
    c_alive = true;
    cout << "\tCase 2: Bob dead, Charlie alive\n";
    Aaron_shoots1(b_alive, c_alive);
    assert(b_alive == false);

    b_alive = true;
    c_alive = false;
    cout << "\tCase 3: Bob alive, Charlie dead\n";
    Aaron_shoots1(b_alive, c_alive);
    assert(c_alive == false);

     cout<< "End of test \n";
}
// ==========================================
// ==========================================

// ==========================================
// 3. Bob's Turn Implementation (Strategy 1)
// ==========================================
void Bob_shoots(bool& A_alive, bool& C_alive) {
    // Bob targets the most accurate shooter still alive.
    // Charlie is 100% accurate, Aaron is 33%. So Bob shoots at Charlie if alive.
    if (C_alive) {
        cout << "\t\tBob is shooting at Charlie\n";
        int shoot_result = rand() % 100;
        if (shoot_result < BOB_ACCURACY) { // 50% chance to hit
            C_alive = false;
            cout << "\t\tCharlie is dead.\n";
        } else {
            cout << "\t\tBob missed\n";
        }
    } else if (A_alive) {
        // If Charlie is dead, Bob targets Aaron
        cout << "\t\tBob is shooting at Aaron\n";
        int shoot_result = rand() % 100;
        if (shoot_result < BOB_ACCURACY) {
            A_alive = false;
            cout << "\t\tAaron is dead.\n";
        } else {
            cout << "\t\tBob missed\n";
        }
    }
}

// ==========================================
// 5. Aaron's Turn Implementation (Strategy 2)
// ==========================================
void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    // Strategy 2: Aaron intentionally misses his first shot when both opponents are alive.
    if (B_alive && C_alive) {
        cout << "\t\tAaron intentionally misses his first shot\n";
        cout << "\t\tBoth Bob and Charlie are alive.\n";
    } 
    else if (C_alive) {
        // If Bob is dead, Aaron shoots at Charlie (most accurate remaining)
        cout << "\t\tAaron is shooting at Charlie\n";
        int shoot_result = rand() % 100;
        if (shoot_result < AARON_ACCURACY) {
            C_alive = false;
            cout << "\t\tCharlie is dead.\n";
        } else {
            cout << "\t\tAaron misses.\n";
        }
    } 
    else if (B_alive) {
        // If Charlie is dead, Aaron shoots at Bob
        cout << "\t\tAaron is shooting at Bob\n";
        int shoot_result = rand() % 100;
        if (shoot_result < AARON_ACCURACY) {
            B_alive = false;
            cout << "\t\tBob is dead.\n";
        } else {
            cout << "\t\tAaron misses.\n";
        }
    }
}

// ==========================================
// Unit Test Driver: Bob_shoots()
// ==========================================
void test_Bob_shoots(void) {
     cout << "\nUnit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";

    bool a_alive = true, c_alive = true;

    cout << "\tCase 1: Aaron alive, Charlie alive\n";
    Bob_shoots(a_alive, c_alive);
    assert(a_alive == true);

    a_alive = false;
    c_alive = true;
    cout << "\tCase 2: Aaron dead, Charlie alive\n";
    Bob_shoots(a_alive, c_alive);
    assert(a_alive == false);

    a_alive = true;
    c_alive = false;
    cout << "\tCase 3: Aaron alive, Charlie dead\n";
    Bob_shoots(a_alive, c_alive);
    assert(c_alive == false);

     cout<< "End of test \n";

}

// ==========================================
// Unit Test Driver: Aaron_shoots2()
// ==========================================
void test_Aaron_shoots2(void) {
    cout << "\nUnit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";

    bool b_alive = true, c_alive = true;

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    Aaron_shoots2(b_alive, c_alive);
    assert(b_alive == true && c_alive == true);

    b_alive = false;
    c_alive = true;
    cout << "\tCase 2: Bob dead, Charlie alive\n";
    Aaron_shoots2(b_alive, c_alive);
    assert(b_alive == false);

    b_alive = true;
    c_alive = false;
    cout << "\tCase 3: Bob alive, Charlie dead\n";
    Aaron_shoots2(b_alive, c_alive);
    assert(c_alive == false);

     cout<< "End of test \n";
}

// ==========================================
// Strategy 2 Simulation Function
// ==========================================
void run_strategy2_simulation(int& aaron_wins, int& bob_wins, int& charlie_wins) {
    aaron_wins = 0;
    bob_wins = 0;
    charlie_wins = 0;

    for (int i = 0; i < TOTAL_RUNS; ++i) {
        bool a_alive = true;
        bool b_alive = true;
        bool c_alive = true;

        // Loop until only one man is left standing
        while ((a_alive && b_alive) || (a_alive && c_alive) || (b_alive && c_alive)) {
            // 1. Aaron's turn (Strategy 2)
            if (a_alive) {
                // Invoke Aaron's strategy 2 turn.
                if (b_alive && c_alive) {
                    // Intentionally miss first shot when both are alive
                    // No change to b_alive or c_alive
                } else if (c_alive) {
                    if (rand() % 100 < AARON_ACCURACY) c_alive = false;
                } else if (b_alive) {
                    if (rand() % 100 < AARON_ACCURACY) b_alive = false;
                }
            }

            // 2. Bob's turn
            if (b_alive) {
                if (c_alive) {
                    if (rand() % 100 < BOB_ACCURACY) c_alive = false;
                } else if (a_alive) {
                    if (rand() % 100 < BOB_ACCURACY) a_alive = false;
                }
            }

            // 3. Charlie's turn (Charlie never misses, 100% accuracy)
            if (c_alive) {
                if (b_alive) {
                    b_alive = false; // Charlie shoots Bob first (most accurate)
                } else if (a_alive) {
                    a_alive = false;
                }
            }
        }

        // Tally the winner
        if (a_alive) aaron_wins++;
        else if (b_alive) bob_wins++;
        else if (c_alive) charlie_wins++;
    }

    // Output results matching rubric format
    cout << "Aaron won " << aaron_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(aaron_wins) / TOTAL_RUNS) * 100 << "%\n";
    cout << "Bob won " << bob_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(bob_wins) / TOTAL_RUNS) * 100 << "%\n";
    cout << "Charlie won " << charlie_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(charlie_wins) / TOTAL_RUNS) * 100 << "%\n";
}
//This concludes Brooks' part of the assignment.

// ==========================================
// ==========================================

void run_strategy1_simulation(int& aaron_wins, int& bob_wins, int& charlie_wins) {

    aaron_wins = 0;
    bob_wins = 0;
    charlie_wins = 0;

    for (int i = 0; i < TOTAL_RUNS; ++i) {
        bool a_alive = true;
        bool b_alive = true;
        bool c_alive = true;

        // Loop until only one man is left standing
        while ((a_alive && b_alive) || (a_alive && c_alive) || (b_alive && c_alive)) {
            // 1. Aaron's turn (Strategy 1)
            if (a_alive) {
                if (c_alive) {
                    if (rand() % 100 < AARON_ACCURACY) c_alive = false;
                } else if (b_alive) {
                    if (rand() % 100 < AARON_ACCURACY) b_alive = false;
                }
            }

            // 2. Bob's turn
            if (b_alive) {
                if (c_alive) {
                    if (rand() % 100 < BOB_ACCURACY) c_alive = false;
                } else if (a_alive) {
                    if (rand() % 100 < BOB_ACCURACY) a_alive = false;
                }
            }

            // 3. Charlie's turn (Charlie never misses, 100% accuracy)
            if (c_alive) {
                if (b_alive) {
                    b_alive = false; // Charlie shoots Bob first (most accurate)
                } else if (a_alive) {
                    a_alive = false;
                }
            }
        }

        // Tally the winner
        if (a_alive) aaron_wins++;
        else if (b_alive) bob_wins++;
        else if (c_alive) charlie_wins++;
    }

    // Output results matching rubric format
    cout << "Aaron won " << aaron_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(aaron_wins) / TOTAL_RUNS) * 100 << "%\n";
    cout << "Bob won " << bob_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(bob_wins) / TOTAL_RUNS) * 100 << "%\n";
    cout << "Charlie won " << charlie_wins << "/" << TOTAL_RUNS << " duels or " 
         << (static_cast<double>(charlie_wins) / TOTAL_RUNS) * 100 << "%\n";
}

// ==========================================
// ==========================================
int main(){
// random 
srand(time(0)); // Seed the random number generator 

cout << "*** Welcome to Brooks and Erics Duel Simulator ***\n";
// test
 test_at_least_two_alive();
   test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

cout << "\nReady to test strategy 1 (run 10000 times):\n\n";
// varibles and run simulations
int aaronwins1, bobwins1, charliewins1;
run_strategy1_simulation(aaronwins1, bobwins1, charliewins1);

cout << "\nReady to test strategy 2 (run 10000 times):\n\n";

int aaronwins2, bobwins2, charliewins2;
run_strategy2_simulation(aaronwins2, bobwins2, charliewins2);
cout << "\n";
double strategy1_aaron_win_percentage = (static_cast<double>(aaronwins1) / TOTAL_RUNS) * 100;
double strategy2_aaron_win_percentage = (static_cast<double>(aaronwins2) / TOTAL_RUNS) * 100;

if (strategy2_aaron_win_percentage > strategy1_aaron_win_percentage) {
    cout << "Strategy 2 is better for Aaron.\n";
} else if (strategy2_aaron_win_percentage < strategy1_aaron_win_percentage) {
    cout << "\tStrategy 1 is better for Aaron.\n";
} else {
    cout << "\tBoth strategies yield the same win percentage for Aaron.\n";



}

    return 0;
}