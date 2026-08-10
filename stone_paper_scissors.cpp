#include <bits/stdc++.h>
#include "my_library.h"
#include<windows.h>
#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")
using namespace std;
using namespace mylib;

enum enchoice { stone = 1, paper = 2, scissor = 3 };

enum enscreen_color { red = 1, green = 2, yellow = 3, clear = 4 };

struct stgame_result {
	short game_round = 0, player1_won_result = 0, computer_won_result = 0, draw_times = 0;
	string game_winner = "";
};

struct stround_details {
	short player_choice = 0, computer_choice = 0, round_num = 0;
	string round_winner = "";
};

void screen_color(enscreen_color color) {
	switch (color)
	{
	case red:
		system("color 4f");
		break;
	case yellow:
		system("color 6f");
		break;
	case green:
		system("color af");
		break;
	default:
		system("CLS");
		system("color 0f");
		break;
	}
}

string how_is_winner_in_this_round(stround_details choice) {
	if (enchoice(choice.player_choice) == paper && enchoice(choice.computer_choice) == stone)
		return "player1";
	else if (enchoice(choice.player_choice) == paper && enchoice(choice.computer_choice) == scissor)
		return "computer";
	else if (enchoice(choice.player_choice) == stone && enchoice(choice.computer_choice) == paper)
		return "computer";
	else if (enchoice(choice.player_choice) == stone && enchoice(choice.computer_choice) == scissor)
		return "player1";
	else if (enchoice(choice.player_choice) == scissor && enchoice(choice.computer_choice) == paper)
		return "player1";
	else if (enchoice(choice.player_choice) == scissor && enchoice(choice.computer_choice) == stone)
		return "computer";

	return "draw";
}

string get_player_choice(int choice) {
	if (enchoice(choice) == paper)
		return "paper";
	else if (enchoice(choice) == stone)
		return "stone";
	else
		return "scissor";
}

string get_computer_choice(int choice) {
	if (enchoice(choice) == paper)
		return "paper";
	else if (enchoice(choice) == stone)
		return "stone";
	else
		return "scissor";
}

void print_round_details(stround_details choice) {
	string computer_choice = get_computer_choice(choice.computer_choice);
	string player1_choice = get_player_choice(choice.player_choice);
	cout << "\n---------------Round[" << choice.round_num << "]----------------\n\n";
	cout << "player1   choice : " << player1_choice << endl;
	cout << "computer  choice : " << computer_choice << endl;
	if (choice.round_winner == "player1") {
		screen_color(green);
		cout << "Round winner     : [player1]\n";
		PlaySound(TEXT("collect-5930.wav"), NULL, SND_FILENAME | SND_SYNC);
	}
	else if (choice.round_winner == "computer") {
		screen_color(red);
		cout << "Round winner     : [computer]\n";
		PlaySound(TEXT("fail-144746.wav"), NULL, SND_FILENAME | SND_SYNC);
	}
	else {
		screen_color(yellow);
		cout << "Round winner     : [No winner]\n";
	}
	cout << "\n-----------------------------------------\n\n";
}

void calculate_result(stgame_result& result, stround_details choice) {
	if (choice.round_winner == "player1")
		result.player1_won_result++;
	else if (choice.round_winner == "computer")
		result.computer_won_result++;
	else
		result.draw_times++;
	result.game_round++;
}

bool restart_game() {
	char choice;
	cout << "\t\t\tDo you want to play again ? Y/N ";
	cin >> choice;
	return (choice == 'y' || choice == 'Y');
}

void get_game_winner(stgame_result& game_result) {
	if (game_result.computer_won_result > game_result.player1_won_result)
		game_result.game_winner = "Computer";
	else if (game_result.computer_won_result < game_result.player1_won_result)
		game_result.game_winner = "Player1";
	else
		game_result.game_winner = "No winner";
}

void print_final_game_result(stgame_result game_result) {
	cout << "\t\t\t---------------------------[GAME RESULTS]---------------------------------\n\n";
	cout << "\t\t\tGame rondes\t   :" << game_result.game_round << "\n";
	cout << "\t\t\tPlayer1 won times  :" << game_result.player1_won_result << "\n";
	cout << "\t\t\tcomputer won times :" << game_result.computer_won_result << "\n";
	cout << "\t\t\tdraw times\t   :" << game_result.draw_times << "\n";
	cout << "\t\t\tGame Winner\t   :" << game_result.game_winner << '\n';
	cout << "\t\t\t--------------------------------------------------------------------------\n";
	if (game_result.game_winner == "Player1") {
		PlaySound(TEXT("congratulations-deep-voice-172193.wav"), NULL, SND_FILENAME | SND_SYNC);
		PlaySound(TEXT("winning-218995.wav"), NULL, SND_FILENAME | SND_SYNC);
	}
	else if(game_result.game_winner == "Computer")
		PlaySound(TEXT("brass-fail-8-a-207130.wav"), NULL, SND_FILENAME | SND_SYNC);
}

void show_game_over_screen() {
	cout << "\n\t\t\t--------------------------------------------------------------------------\n";
	cout << "\t\t\t\t\t\t+++ G A M E O V E R +++ \n";
	cout << "\t\t\t--------------------------------------------------------------------------\n\n";
}

short get_numbers_of_round() {
	short n_round;
	cout << "how many rounds do you want ?  ";
	n_round = get_number_in_range(1, 10);
	return n_round;
}

void read_round_details(stround_details& choice, short round_num) {
	cout << "\nRound [" << round_num << "] begins\n\n";
	cout << "your choice [1]:stone, [2]paper, [3]scissor ? ";
	choice.player_choice = get_number_in_range(1, 3);
	choice.computer_choice = get_random_number(1, 3);
	choice.round_num = round_num;
	choice.round_winner = how_is_winner_in_this_round(choice);
}

void start_game() {
	do {
		screen_color(clear);
		stgame_result game_result;
		stround_details choice;
		short n_of_round = get_numbers_of_round();
		screen_color(clear);
		cout << "\t\t\t\t\t*****************Start game***************** \n";
		PlaySound(TEXT("opening-144757.wav"), NULL, SND_FILENAME | SND_SYNC);
		for (int i = 1; i <= n_of_round; i++) {
			read_round_details(choice, i);
			print_round_details(choice);
			calculate_result(game_result, choice);
		}
		get_game_winner(game_result);
		show_game_over_screen();
		print_final_game_result(game_result);
	} while (restart_game());
}

int main()
{  
	srand((unsigned)time(NULL));
	start_game();
	return 0;
}