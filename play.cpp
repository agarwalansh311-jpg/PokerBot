#include "poker.h" //custom header file for both codes
player p; //opponent
short pot;
char revealed; //how many cards are on the table
short call_cost; //how much does calling cost
card deck[52]; //all the cards
card cards[2]; //your hand
string suits[4]={"♠", "♣", "♥", "♦"}; //the 4 suits (unicode chars)
string values[15]={"0","0","2","3","4","5","6","7","8","9","10","J","Q","K","A"}; //the card values, uses A, K, Q and J to make it more human readable
card table_cards[5]={0}; //cards on table
char hand_strength; //how strong is your hand
signed char weight[291]; //the opponents brain
short chips=10000; //how much money you have
void table(card t[], int len) { //put cards in table cards
    for (int i=0;i<len;i++) {
        table_cards[i]=t[i];
    }
}
char choose(char last_choice) { //choose function for human
    system("cls"); //clear the previous output
    char choice=0;
    cout << "pot is: " << "\033[93m" << pot << "\033[0m" << endl; //show pot in yellow
    cout << "bot had played: " << (int)last_choice << " (0=fold, 1=check/call, 2=raise)" << endl; //show bots last choice
    cout << "cost to call is: " << "\033[93m" << call_cost << "\033[0m" << endl; //show call cost in yellow
    cout << "bot has: " << "\033[93m" << p.chips << "\033[0m" << endl; //show bot's money in yellow
    cout << "you have: " << "\033[93m" << chips << "\033[0m" << endl; //show your money in yellow
    cout << "your hand: ";
    for (int i=0;i<2;i++) {
        cout << values[cards[i].value] << (cards[i].suit>=2?"\033[91m":"\033[96m") << suits[cards[i].suit] << "\033[0m" << " "; //print your cards, cyan for clubs and spades, red for diamonds and hearts
    }
    cout << "\n";
    for (int i=0;i<revealed;i++) {
        cout << values[table_cards[i].value] << (table_cards[i].suit>=2?"\033[91m":"\033[96m") << suits[table_cards[i].suit] << "\033[0m" << " "; //print table cards, cyan for clubs and spades, red for diamonds and hearts
    }
    cout << "\n";
    cout << "please enter your decision (0=fold, 1=check/call, 2=raise): "; //decision reqeuest from human player
    cin >> choice;
    cin.ignore(1000,'\n'); //ignore any second characters for the next second (12 reads as 1)
    return choice-48;
}
void reset() { //bring pot and cards to the normal position
    p.chips-=100; //initial costs
    chips-=100;
    call_cost=0;
    pot=200; //initial pot
    revealed=3; //start with 3 table cards
    memset(p.table_cards,0,15);
    memset(table_cards,0,15);
    for (int i=0;i<4;i++) { //reset the entire deck
        for (int j=0;j<13;j++) {
            deck[i*13+j].value=j+2;
            deck[i*13+j].suit=i;
            deck[i*13+j].in_deck=1;
        }
    }
}
void deal() { //deal cards
    reset(); //bring cards to default position
    for (int i=0;i<2;i++) {
        int number1;
        int number2;
        number1=rand()%52; //pick random cards
        number2=rand()%52;
        while (!deck[number1].in_deck || !deck[number2].in_deck || number1==number2) { //while the cards are already taken or are the same card
            number1=rand()%52; //go pick a different card
            number2=rand()%52;
        }
        p.cards[i]=deck[number1]; //add the cards
        cards[i]=deck[number2];
        deck[number1].in_deck=false; //mark cards as taken
        deck[number2].in_deck=false;
    }
    for (int i=0;i<5;i++) { //do same for table cards
        int number;
        number=rand()%52;
        while (!deck[number].in_deck) {
            number=rand()%52;
        }
        table_cards[i]=deck[number];
        deck[number].in_deck=false;
    }
}
bool play() { //function for playing the game
    p.chips=10000;
    chips=10000; //sets chips
    int hands=0; //counter for number of hands (prevents extremely long games)
    deal(); //deal cards to players
    char last_choice=0; //chracter for opponents choice
    while(p.chips>=100 && chips>=100 && hands<10) { //when both players can afford to play
        card total_cards[7]={cards[0],cards[1],table_cards[0],table_cards[1],table_cards[2],table_cards[3],table_cards[4]}; //set your cards for calculating hand_strength
        hand_strength=best(total_cards); //find how strong your hand is for reveals
        if (revealed>5) { //if every card was revealed
            cout << "bot had: "; //show cards
            for (int i=0;i<2;i++) {
                cout << values[p.cards[i].value] << (p.cards[i].suit>=2?"\033[91m":"\033[96m") << suits[p.cards[i].suit] << "\033[0m" << " "; //prints cards with corresponding suit colors
            }
            cout << "\n";
            if (p.hand_strength>hand_strength) { //if bot is stronger
                cout << "bot won this hand\n";
                p.chips+=pot; //give it the chips
            } else if (hand_strength>p.hand_strength) { //if you're stronger
                cout << "you won this hand\n";
                chips+=pot; //take the chips
            } else { //equally good hands
                cout << "tied hand\n";
                p.chips+=pot/2;
                chips+=pot/2; //split pot
            }
            last_choice=0;
            deal(); //new cards
            hands++;
            cout << "\n";
            system("pause");
            continue;
        }
        card usable_table[revealed]; //cards that you can see
        for (int i=0;i<revealed;i++) {
            usable_table[i]=table_cards[i];
        }
        p.table(usable_table, revealed);
        table(usable_table, revealed); //show cards to players
        last_choice=p.choose(last_choice*40, pot, call_cost, chips, (revealed-3)*40); //bot decides action
        if (last_choice==0) { //folded
            cout << "bot folded\n";
            cout << "bot had: ";
            for (int i=0;i<2;i++) {
                cout << values[p.cards[i].value] << (p.cards[i].suit>=2?"\033[91m":"\033[96m") << suits[p.cards[i].suit] << "\033[0m" << " ";
            }
            cout << "\n";
            system("pause");
            chips+=pot;
            last_choice=0;
            deal(); //new cards
            hands++;
            continue;
        }
        if (last_choice==1) { //call/check
            if (p.chips>call_cost) { //if bot has the money
                p.chips-=call_cost;
                pot+=call_cost; //add to pot
                call_cost=0;
            } else { //else default to fold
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
        if (last_choice==2) { //raise
            if (p.chips>1000) { //if bot has the money
                call_cost=1000;
                p.chips-=call_cost;
                pot+=call_cost; //add 1k to pot
            } else { //else go all in
                call_cost=p.chips;
                pot+=p.chips;
                p.chips=0;
            }
        }
        char last_last_choice=last_choice; //variable to preserve bot's choice incase of typos
        last_choice=choose(last_choice); //ask human player for input
        while (last_choice<0 || last_choice>2) { //error handling for anything other than 0, 1, or 2.
            cout << "I think you made a typo\n";
            system("pause");
            last_choice=choose(last_last_choice); //ask them to make a proper input
        }
        if (last_choice==0) { //human player folded
            p.chips+=pot;
            last_choice=0;
            deal();
            hands++;
            continue;
        }
        if (last_choice==1) { //human player calls
            if (chips>call_cost) {
                chips-=call_cost;
                pot+=call_cost;
                call_cost=0;
            } else { //default to fold if not enough money
                p.chips+=pot;
                last_choice=0;
                deal();
                hands++;
                continue;
            }
        }
        if (last_choice==2) { //human raises
            if (chips>1000) {
                call_cost=1000;
                chips-=call_cost;
                pot+=call_cost;
            } else { //all in
                call_cost=chips;
                pot+=chips;
                chips=0;
            }
        }
        revealed++;
    }
    return p.chips>chips; //return true if bot won, false if human won
}
int main() {
    signed char weights[291]={-54, -33, 62, -30, 57, -114, -128, -121, -92, 114, 95, 35, -122, -78, 108, 68, 48, 94, -90, 3, -94, -128, 62, -111, 16, -78, 99, 92, -75, -93, 43, 54, 31, 107, 49, -4, 12, -40, -41, -48, 51, 84, 122, -119, 31, 32, 109, 29, 121, -61, 88, 96, -63, -28, 3, 113, -45, -92, -57, -87, -86, -44, 101, -34, -30, 21, 26, 34, -77, -33, 12, -16, -73, -105, 13, -128, 11, -103, -106, 102, 44, -7, 8, 26, 41, 12, -90, 49, -101, 26, -84, 110, -33, 57, -108, 106, 78, -113, 7, -84, 76, -108, 27, -72, -82, -122, -124, -84, -67, 52, 50, -9, -19, 103, 104, -59, 120, -60, 1, -118, -7, 108, 83, 76, 96, -118, -90, 19, 7, -99, -112, 33, 45, -58, -6, 31, 122, -123, -97, 93, -62, -81, 121, -103, 71, 99, -110, -73, -54, -109, 5, 9, -116, -4, 119, 5, 27, 91, 54, -120, -63, 109, 119, -114, 82, -44, 112, 91, -67, 99, -100, 64, -35, -68, -29, -89, -24, -75, -99, -18, 20, 46, -128, -111, 16, 124, -111, 29, 80, -115, -5, 90, -51, -105, -49, -22, -13, 127, -13, -23, -93, 53, -10, -67, 64, 127, 22, 82, -56, -97, 1, -31, -113, -27, -22, -55, -124, -32, -71, -99, 4, -86, 107, -43, -116, 89, 19, -100, 106, 110, 50, -36, 89, 121, 78, 14, -127, 37, -1, 66, -53, 58, 48, -31, -63, 68, 51, -24, 89, 98, 93, -125, -64, -43, 0, -54, -43, -124, 110, -47, -57, 87, -99, 107, -42, 2, -115, -109, 100, -113, -48, 12, -102, 6, 5, -15, 2, -38, 82, 78, -51, -13, -97, -42, -45, -97, -8, -110, -67, -89, 57};//paste weights here
    for (int i=0;i<291;i++) {
        p.weight[i]=weights[i]; //copy winner's brain to bot (winner trained from trainer.exe)
    }
    SetConsoleOutputCP(65001); //allow UTF-8 output
    HANDLE hout=GetStdHandle(STD_OUTPUT_HANDLE); //setup code for allowing colors in the terminal
    DWORD dw=0;
    GetConsoleMode(hout, &dw);
    SetConsoleMode(hout, dw | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    srand(time(nullptr)); //seed for rng
    bool winner=play(); //play against the bot
    if (winner) cout << "\033[91m" << "better luck next time!" << "\033[0m" << endl; //loss text
    else cout << "\033[93m" << "congrats!" << "\033[0m" << endl; //win text
    system("pause");
}