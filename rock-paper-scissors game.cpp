#include <cstdlib>    
#include <ctime>     
#include <iostream>
using namespace std;

enum en_winner { player = 1, computer = 2, draw = 3 };
enum en_choices { Rock = 1, paper = 2, scissors = 3 };

struct st_round_info
{
    int round_number = 0;
    string Winner_name;
    en_choices player_choice;
    en_choices computer_choice;
    en_winner round_winner;

};

struct st_game_info
{
    int game_rounds;
    int player_win_times;
    int computer_win_times;
    int draw_times;
    en_winner game_winner;
    string game_winner_name;

};

int random_number(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

int read_how_many_rounds()
{
    int short rounds = 0;
    do
    {
        cout << "How many rounds do you want to play (1 -> 10) ?\n";
        cin >> rounds;
    } while (rounds < 1 || rounds > 10);
    return rounds;
}

en_choices read_player_choice()
{
    int choice = 0;
    do {
        cout << "What is your choice ? (Rock = 1 , Paper = 2 , Scissors = 3) \n";
        cin >> choice;
    } while (choice < 1 || choice > 3);
    return en_choices(choice);
}

en_choices get_computer_choice()
{
    return en_choices(random_number(1, 3));
}

en_winner get_round_winner(st_round_info round_result)
{
    if (round_result.player_choice == round_result.computer_choice)
    {
        return en_winner::draw;
    }

    switch (round_result.player_choice)
    {

    case en_choices::paper:
    {
        if (round_result.computer_choice == en_choices::scissors)
            return en_winner::computer;
        break;
    }

    case en_choices::Rock:
    {
        if (round_result.computer_choice == en_choices::paper)
            return en_winner::computer;
        break;
    }

    case en_choices::scissors:
    {
        if (round_result.computer_choice == en_choices::Rock)
            return en_winner::computer;
        break;
    }
    }

    return en_winner::player;
}

string get_winner_name(en_winner winner)
{
    if (winner == 1)
    {
        return "Player";
    }
    else if (winner == 2)
    {
        return "Computer";
    }
    else if (winner == 3)
    {
        return "Draw";
    }
}

string choice_name(en_choices choice)
{

    if (choice == en_choices::paper)
        return "Paper";
    else if (choice == en_choices::Rock)
        return "Rock";
    else if (choice == en_choices::scissors)
        return "scissors";

}

void set_screen_color(en_winner winner)
{
    if (winner == en_winner::player)
    {
        system("color 2F");
    }

    else if (winner == en_winner::computer)
    {
        system("color 4F");
    }

    else if (winner == en_winner::draw)
    {
        system("color 6F");
    }
}

void print_round_info(st_round_info round_result)
{
    cout << "-----------------------------------------------------\n";
    cout << "Round Number : [" << round_result.round_number + 1 << "]" << endl;
    cout << "Player Choice :" << choice_name(round_result.player_choice) << endl;
    cout << "Computer Choice :" << choice_name(round_result.computer_choice) << endl;
    cout << "Winner Name : " << round_result.Winner_name << endl;
    cout << "_____________________________________________________\n";

    set_screen_color(round_result.round_winner);
}

void Reset_screen()
{
    system("cls");
    system("color 0f");
}

string tabs(short tab)
{
    string t;
    for (int i = 0; i < tab; i++)
    {
        t = t + "\t";
    }
    return t;
}

en_winner game_winner(int player, int computer)
{
    if (player == computer)
    {
        return en_winner::draw;
    }

    else if (player > computer)
    {
        return en_winner::player;
    }

    else if (player < computer)
    {
        return en_winner::computer;
    }
}

void print_game_result(st_game_info game_result)
{
    cout << tabs(4) << "---------------------------------------\n";
    cout << tabs(4) << "               GAME OVER" << endl;
    cout << tabs(4) << "---------------------------------------\n";


    cout << "The Winner is : " << game_result.game_winner_name << endl;
    cout << "Game Rounds : " << game_result.game_rounds << endl;
    cout << "Player Won Times : " << game_result.player_win_times << endl;
    cout << "Computer Won Times : " << game_result.computer_win_times << endl;
    cout << "Draw Times : " << game_result.draw_times << endl;
    set_screen_color(game_result.game_winner);
}
st_game_info Fill_game_result(int rounds, int computer, int player, int draw)
{
    st_game_info game_result;
    game_result.game_rounds = rounds;
    game_result.player_win_times = player;
    game_result.computer_win_times = computer;
    game_result.draw_times = draw;
    game_result.game_winner = game_winner(player, computer);
    game_result.game_winner_name = get_winner_name(game_result.game_winner);

    return game_result;
}

st_game_info play_game(int rounds)
{
    st_round_info round_result;
    int player_win_times = 0, computer_win_times = 0, draw_times = 0;

    for (int Game_rounds = 0; Game_rounds < rounds; Game_rounds++)
    {
        round_result.round_number = Game_rounds;
        round_result.player_choice = read_player_choice();
        round_result.computer_choice = get_computer_choice();
        round_result.round_winner = get_round_winner(round_result);
        round_result.Winner_name = get_winner_name(round_result.round_winner);


        if (round_result.round_winner == en_winner::computer)
            computer_win_times++;
        else if (round_result.round_winner == en_winner::player)
            player_win_times++;
        else if (round_result.round_winner == en_winner::draw)
            draw_times++;

        print_round_info(round_result);
    }
    return Fill_game_result(rounds, computer_win_times, player_win_times, draw_times);
}

void start_game()
{
    char play_again = 'Y';
    do
    {
        Reset_screen();
        st_game_info Game_result = play_game(read_how_many_rounds());
        print_game_result(Game_result);
        cout << "DO you want to play again ? \n";
        cin >> play_again;
    } while (play_again == 'Y' || play_again == 'y');
}

int main()
{
    srand((unsigned)time(NULL));
    start_game();

}

