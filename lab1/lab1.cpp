#include "lab1.h"
using namespace std;
namespace fs = std::filesystem;


int BuyAcres(int& acres, int& wheat, int& price_acre) {
	int acres_buy;
	while (true) {
		cout << "Сколько акров земли вы хотите купить? ";
		cin >> acres_buy;
		if (cin.fail()) {
			cout << "Введите целое число." << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		if (acres_buy < 0) {
			cout << "Количество акров не может быть отрицательным!" << endl;
			continue;
		}
		if (acres_buy > 0) {
			int summary_wheat = acres_buy * price_acre; 

			if (wheat < summary_wheat) {
				cout << "Количество земли, которое вы хотите приобрести, не может быть оплачено имеющейся пшеницей!" << endl; continue;
			}
		}
		break;
	}
	return acres_buy;
}

int SellAcres(int& acres, int& wheat, int& price_acre) {
	int acres_sell;
	while (true) {
		cout << "Сколько акров земли вы хотите продать? ";
		cin >> acres_sell;
		if (cin.fail()) {
			cout << "Ввод неверен. Введите целое число." << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		if (acres_sell < 0) {
			cout << "Количество акров не может быть отрицательным!" << endl;
			continue;
		}
		if (acres < acres_sell) {
			cout << "Количество земли, которое вы хотите продать, превышает общее количество имеющейся пшениицы!" << endl;
			continue;
		}
		else {

		}
		break;
	}
	return acres_sell;
}

int EatingVillagers(int& bushel_wheat) {
	int eating_wheat;
	while (true) {
		cout << "Сколько бушелей пшеницы повелеваешь съесть? ";
		cin >> eating_wheat;
		if (cin.fail()) {
			cout << "Введите целое число." << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		if (eating_wheat > bushel_wheat) {
			cout << "Количество пшеницы, которое вы хотите использовать для населения, превышает общее количество имеющейся пшениицы!" << endl;
			continue;
		}
		if (eating_wheat < 0) {
			cout << "Количество пшеницы не может быть отрицательным!" << endl;
			continue;
		}
		break;
	};
	return eating_wheat;
}

int SowWheat(int& bushet_wheat, int acres_city, int count_people) {
	int acres_sow;
	while (true) {
		cout << "Сколько акров земли повелеваешь засеять ? ";
		cin >> acres_sow;
		if (cin.fail()) {
			cout << "Введите целое число." << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		if (acres_sow > acres_city) {
			cout << "Количество акров, которое вы хотите засеять пшеницей, превышает общее количество имещихся акров земли!" << endl;
			continue;
		}
		if (acres_sow > count_people * 10) {
			cout << "Количество акров, которое вы хотите засеять пшеницей, превышает общее количество рабочей силы жителей!" << endl;
			continue;
		}
		if (acres_sow < 0) {
			cout << "Нельзя засеять отрицательное количество акров земли!" << endl;
			continue;
		}
		if (acres_sow * 0.5 > bushet_wheat) {
			cout << "Не хватает пшеницы на семена!" << endl;
			continue;
		}
		break;
	}
	return int(acres_sow * 0.5);
}

void checkResult(double P, int L) {
	cout << "\nP: " << P << endl;
	cout << "L: " << L << endl;
	if (P > 33.0 && L < 7) {
		cout << "«Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас их города.Теперь вы вынуждены влачить жалкое существование в изгнании»" << endl;
	}
	else if (P > 10.0 && L < 9) {
		cout << "«Вы правили железной рукой, подобно Нерону и Ивану Грозному.Народ вздохнул с облегчением, и никто больше не желает видеть вас правителем»" << endl;
	}
	else if (P > 3.0 && L < 10) {
		cout << "«Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, но многие хотели бы увидеть вас во главе города снова»" << endl;
	}
	else {
		cout << "«Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше»" << endl;
	}
}

void SaveGame(int round, int count_people, int bushel_wheat, int acres_city, int count_starve_death, double death_rate, double P, int L) {
	ofstream save("save.txt");

	if (save.is_open()) {
		save << round << "\n" 
			<< count_people << "\n" 
			<< bushel_wheat << "\n" 
			<< acres_city << "\n" 
			<< count_starve_death << "\n" 
			<< death_rate << "\n"
			<< P << "\n"
			<< L << "\n"
			<< endl;
		save.close();
	}
	cout << "Успешное сохранение в файле save.txt" << endl;
	
}

void LoadGame(int& round, int& count_people, int& bushel_wheat, int& acres_city, int& count_starve_death, double& death_rate, double& P, int& L) {
	ifstream save("save.txt");

	if (save.is_open()) {
		save >> round 
			>> count_people 
			>> bushel_wheat 
			>> acres_city 
			>> count_starve_death 
			>> death_rate 
			>> P 
			>> L;
		save.close();
	}
	cout << "Выполнена загрузка сохранения из файла save.txt" << endl;
}

int main()
{
	setlocale(LC_ALL, "RUS");
	int round = 1;
	int count_of_people = 100;
	int bushel_of_wheat = 2800;
	int acres_of_city = 1000;
	int count_starve_death = 0;
	double death_rate = 0;

	double P = 0;
	int L = 0;

	random_device random;
	mt19937 generation(random());
	bernoulli_distribution plague(0.15);
	bernoulli_distribution thief(0.20); 
	bernoulli_distribution fair(0.20); 

	uniform_int_distribution<int> wheat_dist(1, 6);
	uniform_int_distribution<int> acres_price_dist(17, 26);

	if (fs::exists("save.txt")) { 
		cout << "Найдено сохранение. Хотите продолжить? (1 - Да, 0 - Нет): ";
		int choice;
		cin >> choice;
		if (choice == 1) {
			LoadGame(round, count_of_people, bushel_of_wheat, acres_of_city, count_starve_death, death_rate, P, L);
		}
	}

	while (round < 11) {

		if (round > 1) {
			cout << "Хотите выйти и сохранить игру? (1 - Да, (другой символ) - Нет): ";
			int exit;
			cin >> exit;
			if (exit == 1) {
				SaveGame(round, count_of_people, bushel_of_wheat, acres_of_city, count_starve_death, death_rate, P, L);
				cout << "Игра завершена." << endl;
				return 0; 
			}
		}

		cout << "Мой повелитель, соизволь поведать тебе" << endl;
		cout << "В году " << round << " твоего высочайшего правления" << endl;

		uniform_int_distribution<int> rats_dist(0, int(bushel_of_wheat * 0.07));
		int count_wheat_from_acre = wheat_dist(generation);
		int price_of_acres = acres_price_dist(generation);

		if (count_starve_death > 0) {
			cout << format("Из-за голода умерло {} человек.", count_starve_death) << format(" Осталось {} человек", count_of_people) << endl;
			if (death_rate > 45) {
				cout << "Умерло более 45 процентов населения, игра окончена!" << endl;
				break;
			}
		}

		if (count_of_people == 0 || count_of_people < 0) {
			cout << "Игра окончена, все населения города вымерло" << endl;
			break;
		}

		int new_villages = count_starve_death / 2 + ((5 - count_wheat_from_acre) * bushel_of_wheat) / 600 + 1;
		if (new_villages < 0) {
			new_villages = 0;
		}
		else if (new_villages > 50) {
			new_villages = 50;
		}

		if (new_villages > 0) {
			cout << format("Прибыло {} новых жителей;", new_villages) << endl;
		}
		P += death_rate; 
		count_of_people += new_villages;

		count_starve_death = 0;
		death_rate = 0; 

		if (plague(generation)) {
			count_of_people /= 2;
			cout << "Чума уничтожила половину населения;" << endl;
		}
		if (fair(generation)) {
			int fair_wheat = bushel_of_wheat * 0.05;
			bushel_of_wheat += fair_wheat;
			cout << "В нашем городе прошла ярмарка, за это время вы смогли получить " << fair_wheat << " бушеля пшеницы;" << endl;
		}
		if (thief(generation)) {
			int thief_wheat = bushel_of_wheat * 0.07;
			bushel_of_wheat -= thief_wheat;
			cout << "Разбойники устроили набег на наш город, было украдено: "<< thief_wheat << " бушелей пшеницы, оставив " << bushel_of_wheat << " бушеля в амбарах;" << endl;
		}

		cout << format("Население города сейчас составляет {} человек;", count_of_people) << endl;

		if (round > 1) {
			int total_wheat_from_acres = acres_of_city * count_wheat_from_acre;
			bushel_of_wheat += total_wheat_from_acres;

			cout << "Мы собрали " << total_wheat_from_acres << " бушелей пшеницы, по " << count_wheat_from_acre << " с акра;" << endl;
		}
		
		int rat_eat_wheat = rats_dist(generation);
		bushel_of_wheat -= rat_eat_wheat;
		cout << "Крысы истребили " << rat_eat_wheat << " бушелей пшеницы, оставив " << bushel_of_wheat << " бушеля в амбарах;" << endl;

		cout << "Город сейчас занимает " << acres_of_city << " акров;" << endl;
		cout << "1 акр земли стоит сейчас " << price_of_acres << " бушель." << endl;
		cout << "Что пожелаешь, повелитель?" << endl;

		bool valid_input = false;
		while (!valid_input) {
			int buy_acres = BuyAcres(acres_of_city, bushel_of_wheat, price_of_acres);

			if (buy_acres == 0) {
				int sell_acres = SellAcres(acres_of_city, bushel_of_wheat, price_of_acres);
				int eating_wheat = EatingVillagers(bushel_of_wheat);
				int sow_wheat = SowWheat(bushel_of_wheat, acres_of_city, count_of_people);

				int optimum = count_of_people * 20;
				int real_food = min(eating_wheat, optimum);

				// проверка 
				int sow_seed_cost = sow_wheat;
				int temp_wheat = bushel_of_wheat;

				temp_wheat += sell_acres * price_of_acres;
				temp_wheat -= real_food;
				temp_wheat -= sow_seed_cost;

				if (temp_wheat < 0) {
					cout << "О, повелитель, пощади нас! У нас только " << count_of_people << " человек, " << bushel_of_wheat << " бушелей пшеницы и " << acres_of_city << " акров земли!" << endl;
					continue;
				}

				//1 
				acres_of_city -= sell_acres;
				bushel_of_wheat += sell_acres * price_of_acres;

				//2
				bushel_of_wheat -= real_food;

				int people_survive = real_food / 20;

				if (people_survive > count_of_people) {
					people_survive = count_of_people;
				}

				int people_starved = count_of_people - people_survive;

				if (people_starved > 0) {
					count_starve_death = people_starved;
					double death_rate_round = 100.0 * people_starved / (people_starved + people_survive);
					death_rate = death_rate_round;
					count_of_people = people_survive;
				}

				//3
				bushel_of_wheat -= sow_wheat;

			}
			else {
				int eating_wheat = EatingVillagers(bushel_of_wheat);
				int sow_wheat = SowWheat(bushel_of_wheat, acres_of_city, count_of_people);

				int optimum = count_of_people * 20;
				int real_food = min(eating_wheat, optimum);

				// проверка 
				int sow_seed_cost = sow_wheat;
				int temp_wheat = bushel_of_wheat;

				temp_wheat -= buy_acres * price_of_acres;
				temp_wheat -= real_food;
				temp_wheat -= sow_seed_cost;

				if (temp_wheat < 0) {
					cout << "О, повелитель, пощади нас! У нас только " << count_of_people << " человек, " << bushel_of_wheat << " бушелей пшеницы и " << acres_of_city << " акров земли!" << endl;
					continue;
				}

				//1
				acres_of_city += buy_acres;
				bushel_of_wheat -= buy_acres * price_of_acres;

				//2
				bushel_of_wheat -= real_food;

				int people_survive = real_food / 20;

				if (people_survive > count_of_people) {
					people_survive = count_of_people;
				}

				int people_starved = count_of_people - people_survive;

				if (people_starved > 0) {
					count_starve_death = people_starved;
					double death_rate_round = 100.0 * people_starved / (people_starved + people_survive);
					death_rate = death_rate_round;
					count_of_people = people_survive;
				}

				//3
				bushel_of_wheat -= sow_wheat;
			}
			valid_input = true;
		}
		cout << "#######################" << endl;
		round++;
	}
	if (round > 10) {
		P /= 10;
		L = acres_of_city / count_of_people;
		checkResult(P, L);
	}
}
