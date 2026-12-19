#include "poker.h"
player p;
short pot;
char revealed;
short call_cost;
card deck[52];
card cards[2];
string suits[4]={"♠", "♣", "♥", "♦"};
string values[15]={"0","0","2","3","4","5","6","7","8","9","10","J","Q","K","A"};
card table_cards[5]={0};
char hand_strength;
signed char weight[291];
short chips=10000;
void table(card t[], int len) {
    for (int i=0;i<len;i++) {
        table_cards[i]=t[i];
    }
}
char choose(char last_choice) {
    system("cls");
    char choice=0;
    cout << "pot is: " << "\033[93m" << pot << "\033[0m" << endl;
    cout << "bot had played: " << (int)last_choice << " (0=fold, 1=check/call, 2=raise)" << endl;
    cout << "cost to call is: " << "\033[93m" << call_cost << "\033[0m" << endl;
    cout << "bot has: " << "\033[93m" << p.chips << "\033[0m" << endl;
    cout << "you have: " << "\033[93m" << chips << "\033[0m" << endl;
    cout << "your hand: ";
    for (int i=0;i<2;i++) {
        cout << values[cards[i].value] << (cards[i].suit>=2?"\033[91m":"\033[96m") << suits[cards[i].suit] << "\033[0m" << " ";
    }
    cout << "\n";
    for (int i=0;i<revealed;i++) {
        cout << values[table_cards[i].value] << (table_cards[i].suit>=2?"\033[91m":"\033[96m") << suits[table_cards[i].suit] << "\033[0m" << " ";
    }
    cout << "\n";
    cout << "please enter your decision (0=fold, 1=check/call, 2=raise): ";
    cin >> choice;
    return choice-48;
}
void reset() {
    p.chips-=100;
    chips-=100;
    call_cost=0;
    pot=200;
    revealed=3;
    memset(p.table_cards,0,15);
    memset(table_cards,0,15);
    for (int i=0;i<4;i++) {
        for (int j=0;j<13;j++) {
            deck[i*13+j].value=j+2;
            deck[i*13+j].suit=i;
            deck[i*13+j].in_deck=1;
        }
    }
}
void deal() {
    reset();
    for (int i=0;i<2;i++) {
        int number1;
        int number2;
        number1=rand()%52;
        number2=rand()%52;
        while (!deck[number1].in_deck || !deck[number2].in_deck || number1==number2) {
            number1=rand()%52;
            number2=rand()%52;
        }
        p.cards[i]=deck[number1];
        cards[i]=deck[number2];
        deck[number1].in_deck=false;
        deck[number2].in_deck=false;
    }
    for (int i=0;i<5;i++) {
        int number;
        number=rand()%52;
        while (!deck[number].in_deck) {
            number=rand()%52;
        }
        table_cards[i]=deck[number];
        deck[number].in_deck=false;
    }
}
bool play() {
    p.chips=10000;
    chips=10000;
    int hands=0;
    deal(); //end of setup
    char last_choice=0;
    while(p.chips>=100 && chips>=100 && hands<10) {
        card total_cards[7]={cards[0],cards[1],table_cards[0],table_cards[1],table_cards[2],table_cards[3],table_cards[4]};
        hand_strength=best(total_cards);
        if (revealed>5) {
            cout << "bot had: ";
            for (int i=0;i<2;i++) {
                cout << values[p.cards[i].value] << (p.cards[i].suit>=2?"\033[91m":"\033[96m") << suits[p.cards[i].suit] << "\033[0m" << " ";
            }
            cout << "\n";
            if (p.hand_strength>hand_strength) {
                cout << "bot won this hand\n";
                p.chips+=pot;
                last_choice=0;
                deal();
                hands++;
            } else if (hand_strength>p.hand_strength) {
                cout << "you won this hand\n";
                chips+=pot;
                last_choice=0;
                deal();
                hands++;
            } else {
                cout << "tied hand\n";
                p.chips+=pot/2;
                chips+=pot/2;
                last_choice=0;
                deal();
                hands++;
            }
            cout << "\n";
            system("pause");
            continue;
        }
        card usable_table[revealed];
        for (int i=0;i<revealed;i++) {
            usable_table[i]=table_cards[i];
        }
        p.table(usable_table, revealed);
        table(usable_table, revealed);
        last_choice=p.choose(last_choice*40, pot, call_cost, chips, (revealed-3)*40);
        if (last_choice==0) {
            cout << "bot folded\n";
            cout << "bot had: ";
            for (int i=0;i<2;i++) {
                cout << values[p.cards[i].value] << (p.cards[i].suit>=2?"\033[91m":"\033[96m") << suits[p.cards[i].suit] << "\033[0m" << " ";
            }
            cout << "\n";
            system("pause");
            chips+=pot;
            last_choice=0;
            deal();
            hands++;
            continue;
        }
        if (last_choice==1) {
            if (p.chips>call_cost) {
                p.chips-=call_cost;
                pot+=call_cost;
                call_cost=0;
            } else {
                cout << "bot folded\n";
                cout << "bot had: ";
                for (int i=0;i<2;i++) {
                    cout << values[p.cards[i].value] << (p.cards[i].suit>=2?"\033[91m":"\033[96m") << suits[p.cards[i].suit] << "\033[0m" << " ";
                }
                cout << "\n";
                system("pause");
                chips+=pot;
                last_choice=0;
                deal();
                hands++;
                continue;
            }
        }
        if (last_choice==2) {
            if (p.chips>1000) {
                call_cost=1000;
                p.chips-=call_cost;
                pot+=call_cost;
            } else {
                call_cost=p.chips;
                pot+=p.chips;
                p.chips=0;
            }
        }
        char last_last_choice=last_choice;
        last_choice=choose(last_choice);
        if (last_choice==0) {
            p.chips+=pot;
            last_choice=0;
            deal();
            hands++;
            continue;
        }
        if (last_choice==1) {
            if (chips>call_cost) {
                chips-=call_cost;
                pot+=call_cost;
                call_cost=0;
            } else {
                p.chips+=pot;
                last_choice=0;
                deal();
                hands++;
                continue;
            }
        }
        if (last_choice==2) {
            if (chips>1000) {
                call_cost=1000;
                chips-=call_cost;
                pot+=call_cost;
            } else {
                call_cost=chips;
                pot+=chips;
                chips=0;
            }
        }
        while (last_choice<0 || last_choice>2) {
            cout << "I think you made a typo\n";
            system("pause");
            last_choice=choose(last_last_choice);
            if (last_choice==0) {
                p.chips+=pot;
                last_choice=0;
                deal();
                hands++;
                continue;
            }
            if (last_choice==1) {
                if (chips>call_cost) {
                    chips-=call_cost;
                    pot+=call_cost;
                    call_cost=0;
                } else {
                    p.chips+=pot;
                    last_choice=0;
                    deal();
                    hands++;
                    continue;
                }
            }
            if (last_choice==2) {
                if (chips>1000) {
                    call_cost=1000;
                    chips-=call_cost;
                    pot+=call_cost;
                } else {
                    call_cost=chips;
                    pot+=chips;
                    chips=0;
                }
            }
        }
        revealed++;
    }
    return p.chips>chips;
}
int main() {
    signed char weights[291]={-54, -33, 62, -30, 57, -114, -128, -121, -92, 114, 95, 35, -122, -78, 108, 68, 48, 94, -90, 3, -94, -128, 62, -111, 16, -78, 99, 92, -75, -93, 43, 54, 31, 107, 49, -4, 12, -40, -41, -48, 51, 84, 122, -119, 31, 32, 109, 29, 121, -61, 88, 96, -63, -28, 3, 113, -45, -92, -57, -87, -86, -44, 101, -34, -30, 21, 26, 34, -77, -33, 12, -16, -73, -105, 13, -128, 11, -103, -106, 102, 44, -7, 8, 26, 41, 12, -90, 49, -101, 26, -84, 110, -33, 57, -108, 106, 78, -113, 7, -84, 76, -108, 27, -72, -82, -122, -124, -84, -67, 52, 50, -9, -19, 103, 104, -59, 120, -60, 1, -118, -7, 108, 83, 76, 96, -118, -90, 19, 7, -99, -112, 33, 45, -58, -6, 31, 122, -123, -97, 93, -62, -81, 121, -103, 71, 99, -110, -73, -54, -109, 5, 9, -116, -4, 119, 5, 27, 91, 54, -120, -63, 109, 119, -114, 82, -44, 112, 91, -67, 99, -100, 64, -35, -68, -29, -89, -24, -75, -99, -18, 20, 46, -128, -111, 16, 124, -111, 29, 80, -115, -5, 90, -51, -105, -49, -22, -13, 127, -13, -23, -93, 53, -10, -67, 64, 127, 22, 82, -56, -97, 1, -31, -113, -27, -22, -55, -124, -32, -71, -99, 4, -86, 107, -43, -116, 89, 19, -100, 106, 110, 50, -36, 89, 121, 78, 14, -127, 37, -1, 66, -53, 58, 48, -31, -63, 68, 51, -24, 89, 98, 93, -125, -64, -43, 0, -54, -43, -124, 110, -47, -57, 87, -99, 107, -42, 2, -115, -109, 100, -113, -48, 12, -102, 6, 5, -15, 2, -38, 82, 78, -51, -13, -97, -42, -45, -97, -8, -110, -67, -89, 57};//paste weights here
    for (int i=0;i<291;i++) {
        p.weight[i]=weights[i];
    }
    SetConsoleOutputCP(65001);
    HANDLE hout=GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dw=0;
    GetConsoleMode(hout, &dw);
    SetConsoleMode(hout, dw | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    srand(time(nullptr));
    bool winner=play();
    if (winner) cout << "\033[91m" << "better luck next time!" << "\033[0m" << endl;
    else cout << "\033[93m" << "congrats!" << "\033[0m" << endl;
    system("pause");
}