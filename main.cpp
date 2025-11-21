#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib> // For system("clear") or "cls"

using namespace std;

// --- VISUAL CONFIGURATION (ANSI COLORS) ---
#define RESET   "\033[0m"
#define RED     "\033[1;31m" // Bold Red
#define CYAN    "\033[1;36m" // Bold Cyan
#define YELLOW  "\033[1;33m" // Bold Yellow
#define GREEN   "\033[1;32m" // Bold Green
#define GRAY    "\033[1;30m" // Gray for grid lines

// Helper to clear terminal
void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Helper to print a nice header
void print_header1() {
    cout << YELLOW << "=============================================" << RESET << "\n";
    cout << YELLOW << "       THE IMPOSSIBLE TIC-TAC-TOE            " << RESET << "\n";
    cout << YELLOW << "=============================================" << RESET << "\n\n";
}
void print_header2() {
    cout << YELLOW << "=============================================" << RESET << "\n";
    cout << YELLOW << "       THE 2 PLAYER TIC-TAC-TOE            " << RESET << "\n";
    cout << YELLOW << "=============================================" << RESET << "\n\n";
}


// Helper to print the board strings with colors
void print_colored_row(string s) {
    cout << "                  "; // Indentation
    for (char c : s) {
        if (c == 'X') {
            cout << RED << "X" << RESET;
        } else if (c == 'O') {
            cout << CYAN << "O" << RESET;
        } else if (c == '|') {
            cout << GRAY << "|" << RESET;
        } else if (isdigit(c)) {
             // Show numbers faintly so users know where to type
            cout << "" << c << "";
        } else {
            cout << c;
        }
    }
    cout << "\n";
}

// Helper to print the full board visual
void draw_board(string s1, string s2, string s3) {
    cout << GRAY << "                     |   |    " << RESET << "\n";
    print_colored_row(s1);
    cout << GRAY << "                  ___|___|___ " << RESET << "\n";
    cout << GRAY << "                     |   |    " << RESET << "\n";
    print_colored_row(s2);
    cout << GRAY << "                  ___|___|___ " << RESET << "\n";
    cout << GRAY << "                     |   |    " << RESET << "\n";
    print_colored_row(s3);
    cout << GRAY << "                     |   |    " << RESET << "\n";
}

// --- GAME LOGIC (UNTOUCHED) ---

bool non_threat_move(int &last_X,vector<int> &move_Set){
    if(move_Set[4]==-1 && move_Set[6]==0 && move_Set[8]==0){
        for(int i=1;i<=9;i++){
            if(i!=4 && i!=6 && i!=8){
                if(move_Set[i]!=i){
                    return false;
                }
            }
        }
        move_Set[9]=-1;
        last_X=9;
        return true;
    }
    if(move_Set[9]==-1 && move_Set[5]==0 && move_Set[1]==0){
        for(int i=1;i<=9;i++){
            if(i!=9 && i!=1 && i!=5){
                if(move_Set[i]!=i){
                    return false;
                }
            }
        }
        move_Set[3]=-1;
        last_X=3;
        return true;
    }
    return false;
}
bool Can_X_Win(int &last_X,vector<int> &move_Set){
    // This function is to check if there is a winning move for X(computer)
    //To check for row
    for(int i=1;i<=3;i++){
        if((move_Set[i]==-1 && move_Set[i+3]==-1) || (move_Set[i]==-1 && move_Set[i+6]==-1) || (move_Set[i+3]==-1 && move_Set[i+6]==-1)){
            for(int j=i;j<=9;j+=3){
                if(move_Set[j]==j){
                    last_X=j;
                    move_Set[j]=-1;
                    return true;
                }
            }
        }
    }
    //To check for column
    for(int i:{1,4,7}){
        if((move_Set[i]==-1 && move_Set[i+1]==-1) || (move_Set[i]==-1 && move_Set[i+2]==-1) || (move_Set[i+2]==-1 && move_Set[i+1]==-1)){
            for(int j=i;j<=i+2;j++){
                if(move_Set[j]==j){
                    last_X=j;
                    move_Set[j]=-1;
                    return true;
                }
            }
        }
    }  
    //To check for diagonal
    if((move_Set[1]==-1 && move_Set[5]==-1) || (move_Set[1]==-1 && move_Set[9]==-1) || (move_Set[5]==-1 && move_Set[9]==-1)){
        for(int i:{1,5,9}){
            if(move_Set[i]==i){
                    last_X=i;
                    move_Set[i]=-1;
                    return true;
                }
        }
    }
    else if((move_Set[7]==-1 && move_Set[5]==-1) || (move_Set[7]==-1 && move_Set[3]==-1) || (move_Set[5]==-1 && move_Set[3]==-1)){
        for(int i:{7,5,3}){
            if(move_Set[i]==i){
                    last_X=i;
                    move_Set[i]=-1;
                    return true;
                }
        }
    }
    return false;
}
bool check_draw(vector<int> &move_Set){
    for(int i=1;i<=9;i++){
        if(move_Set[i]==i){
            return false;
        }
    }
    return true;
}
bool check_win(vector<int> &move_Set) {
    // Check Rows
    for (int i = 1; i <= 7; i += 3) {
        if (move_Set[i] == move_Set[i+1] && move_Set[i+1] == move_Set[i+2]) return true;
    }
    // Check Columns
    for (int i = 1; i <= 3; i++) {
        if (move_Set[i] == move_Set[i+3] && move_Set[i+3] == move_Set[i+6]) return true;
    }
    
    if (move_Set[1] == move_Set[5] && move_Set[5] == move_Set[9]) return true;
    if (move_Set[3] == move_Set[5] && move_Set[5] == move_Set[7]) return true;

    return false;
}
void player_move(char input, string &s1, string &s2 , string &s3,char x,vector<int> &move_Set,int &last_X){
    int t;
    t=input-'0';
    if(x=='O'){
        move_Set[t]=0;
    }else{
        move_Set[t]=-1;
        last_X=t;
    }
        if(t>=1 && t<=3){
            for(char &ch: s1){
            if(ch==input){
                ch=x;
                break;
            }
        }
        }else if(t>=4 && t<=6){
            for(char &ch: s2){
            if(ch==input){
                ch=x;
                break;
            }
        }
        }else{
            for(char &ch: s3){
            if(ch==input){
                ch=x;
                break;
            }
        }
        }
}
void first_turn(char user_input, string &s1, string &s2 , string &s3,int &last_X,vector<int> &move_Set){
    if(user_input=='9' || user_input=='3' || user_input=='1'|| user_input=='7' ){
        for(int i=0;i<s2.size();i++){
            if(s2[i]=='5'){
                move_Set[5]=-1;
                last_X=5;
                s2[i]='X';
                break;
            }
        }
    }
    else if(user_input=='2'||user_input=='4'||user_input=='6'||user_input=='8'){
        char target;
        if(user_input=='4'||user_input=='6'){
            if(user_input=='4'){target='6';}
            else{target='4';}
            for(char &ch:s2){
            if(ch==target){
                ch='X';
                break;
            }
            }
        }else{
            if(user_input=='2'){target='8';}
            else{target='2';}
            for(char &ch:s3){
                if(ch==target){
                    ch='X';
                    break;
                }
            }
            for(char &ch:s1){
                if(ch==target){
                    ch='X';
                    break;
                }
            }
        }
        last_X=target-'0';
        move_Set[last_X]=-1;
    }else{
        for(int i=0;i<s3.size();i++){
            if(s3[i]=='9'){
                move_Set[9]=-1;
                last_X=9;
                s3[i]='X';
                break;
            }
        }
    }
}
void other_turns(int &last_X,vector<int> &move_Set){ 
    if(!(Can_X_Win(last_X,move_Set))){
    int threat=0,pos_to_move,k=1;
    for(int i=1;i<=3;i++){
        if((move_Set[i]==0 && move_Set[i+3]==0) || (move_Set[i]==0 && move_Set[i+6]==0) || (move_Set[i+3]==0 && move_Set[i+6]==0)){
            for(int j=i;j<=9;j+=3){
                if(move_Set[j]==j){
                    threat=1;
                    pos_to_move=j;
                    last_X=j;
                    break;
                }
            }
        }
        if(threat==1){break;}
        else{
        if(i==2){k=4;}
        if(i==3){k=7;}    
        if((move_Set[k]==0 && move_Set[k+1]==0) || (move_Set[k]==0 && move_Set[k+2]==0) || (move_Set[k+1]==0 && move_Set[k+2]==0)){
            for(int j=k;j<=k+2;j++){
                if(move_Set[j]==j){
                    threat=1;
                    pos_to_move=j;
                    last_X=j;
                    break;
                }
            }
        }
        if(threat){break;}
        else{
            if(move_Set[5]==5){
                if((move_Set[1]==0 && move_Set[9]==0)||(move_Set[7]==0 && move_Set[3]==0)){
                    threat=1;
                    last_X=5;
                    pos_to_move=5;
                }
            }
            else if( move_Set[5]==0){
                if((move_Set[1]==0 && move_Set[9]!=-1) || (move_Set[9]==0 && move_Set[1]!=-1)||(move_Set[7]==0 && move_Set[3]!=-1)|| (move_Set[3]==0 && move_Set[7]!=-1)){
                    for(int it:{1,9,7,3}){
                        if(move_Set[it]==0){
                            threat=1;
                            if(it==1){last_X=9;}
                            else if(it==9){last_X=1;}
                            else if(it==7){last_X=3;}
                            else {last_X=7;}
                            pos_to_move=last_X;
                            break;
                        }
                    }
                    
                }
            }
        }
    }
    }
    if(threat){
        last_X=pos_to_move;
        move_Set[pos_to_move]=-1;
    }else{
        if(!non_threat_move(last_X,move_Set)){
        if(last_X==1){
            for(int it:{5,2,4}){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            }
        }
        else if(last_X==3){
            for(int it:{5,2,6}){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            }   
        }
        else if(last_X==7){
            for(int it:{5,4,8}){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            } 
        }
        else if(last_X==9){
            for(int it:{5,6,8}){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            }
        }
        else if(last_X==4){
            for(int it:{5,1,2,7,8}){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            }
        }
        else if(last_X==6){
            for(int it:{5,3,2,9,8}){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            }
        }
        else if(last_X==2){
            for(int it:{5,1,4,6,3}){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            }
        }
        else if(last_X==8){
            for(int it:{5,7,4,6,9}){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            }
        }
        else{
            for(int it=1;it<=9;it++){
                if(move_Set[it]==it){
                    move_Set[it]=-1;
                    last_X=it;
                    break;
                }
            }
        }
    }
    }
} 
}

// --- MODIFIED DISPLAY FUNCTIONS ---

void single_player(vector<int> &move_Set){
    char input;int flag_first_turn=1;int last_X=0,t=0;
    char x,y;
    std::string s1=" 1 | 2 | 3 ",s2=" 4 | 5 | 6 ",s3=" 7 | 8 | 9 ";
    
    while(true){
        // Clear and Draw Board at start of loop
        clear_screen();
        print_header1();
        draw_board(s1, s2, s3);

        cout<<"\n           Enter where you want to move [1-9]: ";
        cin>>input;
        t=input-'0';
        while((move_Set[t]!=t)){
            cout<<"           " << RED << "Value occupied! Try another: " << RESET;
            cin>>input;
            t=input-'0';
        }
        x='O';
        player_move(input,s1,s2,s3,x,move_Set,last_X);
        if(flag_first_turn==1){
            first_turn(input,s1,s2,s3,last_X,move_Set);
            flag_first_turn=0;}
        else{
            if(check_win(move_Set)){
                clear_screen();
                print_header1();
                draw_board(s1, s2, s3);
                cout << "\n             " << GREEN << "WE HAVE A WINNER!!!" << RESET << "\n";
                break;
            }
            other_turns(last_X,move_Set);
            x='X';
            y=last_X+'0';
            player_move(y,s1,s2,s3,x,move_Set,last_X);
        }

        // Final check loop to display result
        if(check_win(move_Set)){
            clear_screen();
            print_header1();
            draw_board(s1, s2, s3);
            cout << "\n             " << GREEN << "WE HAVE A WINNER!!!" << RESET << "\n";
            break;
        }
        if (check_draw(move_Set)){
            clear_screen();
            print_header1();
            draw_board(s1, s2, s3);
            cout << "\n             " << YELLOW << "WE HAVE A DRAW!" << RESET << "\n";
            break;
        }
    }
}
void Two_player(vector<int> &move_Set){
    char input;int turn=1,t;
    char x,y;string z;
    
    clear_screen();
    print_header2();
    cout<<"\nPLAYER ONE CHOOSE YOUR SYMBOL O or X: ";
    cin>>x;
    
    std::string s1=" 1 | 2 | 3 ",s2=" 4 | 5 | 6 ",s3=" 7 | 8 | 9 ";
    
    if(x=='X'){y='O';}
    else{y='X';}
    while(true){
        clear_screen();
        print_header2();
        draw_board(s1, s2, s3);

        if(turn==1){
            cout<<"\n           Player 1 (" << x << ") where do you want to move: ";
            cin>>input;
            t=input-'0';
            while((move_Set[t]!=t)){
                cout<<"           " << RED << "Value occupied! Try another: " << RESET;
                cin>>input;
                t=input-'0';
            }
            player_move(input,s1,s2,s3,x,move_Set,t);
            
            if(check_win(move_Set)){
                clear_screen();
                print_header2();
                draw_board(s1, s2, s3);
                cout << "\n             " << GREEN << "PLAYER 1 WINS!!!" << RESET << "\n";
                break;
            }
            if (check_draw(move_Set)){
                clear_screen();
                print_header2();
                draw_board(s1, s2, s3);
                cout << "\n             " << YELLOW << "WE HAVE A DRAW!" << RESET << "\n";
                break;
            }
            turn=2;
        }
        else{
            cout<<"\n           Player 2 (" << y << ") where do you want to move: ";
            cin>>input;
            t=input-'0';
            while((move_Set[t]!=t)){
                cout<<"           " << RED << "Value occupied! Try another: " << RESET;
                cin>>input;
                t=input-'0';
            }
            player_move(input,s1,s2,s3,y,move_Set,t);
            
            if(check_win(move_Set)){
                clear_screen();
                print_header2();
                draw_board(s1, s2, s3);
                cout << "\n             " << GREEN << "PLAYER 2 WINS!!!" << RESET << "\n";
                break;
            }
            if (check_draw(move_Set)){
                clear_screen();
                print_header2();
                draw_board(s1, s2, s3);
                cout << "\n             " << YELLOW << "WE HAVE A DRAW!" << RESET << "\n";
                break;
            }       
            turn=1;            
        }
    }
}

void start(){
    clear_screen();
    std::vector<int> move_Set(20);
    int style_play;
    
    cout << YELLOW << "=============================================" << RESET << "\n";
    cout << YELLOW << "          WELCOME TO TIC-TAC-TOE             " << RESET << "\n";
    cout << YELLOW << "=============================================" << RESET << "\n";
    cout << "\n           1. Single Player (Impossible AI)";
    cout << "\n           2. Two Player Mode";
    cout << "\n\n           Enter Selection [1 or 2]: ";
    cin>>style_play;
    for(int i=1;i<=9;i++){
        move_Set[i]=i;}
    if(style_play==1){
        single_player(move_Set);
    }else{
        Two_player(move_Set);
    }
}

int main() {
    start();
    return 0;
}