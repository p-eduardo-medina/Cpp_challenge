// VeryHardChallengeNovember.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <string> 
#include <numeric>
#include <vector>
#include <map>

struct Student {
	std::string name;
	std::vector<int>notes;
};
std::map<int, int> getNotesDistribution(const std::vector<Student>& students) {
	std::vector<int> validNotes;
	for (const auto& student : students) {
		std::copy_if(student.notes.begin(), student.notes.end(),
			std::back_inserter(validNotes),
			[](int note) { return note >= 1 && note <= 5; }); //Función Lambda  [](int note)
	}

	return std::accumulate(
		validNotes.begin(), validNotes.end(),
		std::map<int, int>{}, //Valor antes de iniciar
		[](std::map<int, int> distribution, int note) {
			++distribution[note];
			return distribution;
		});
}

//#include <map>
std::map<int,int> GetFnP(long long n) {
	std::map<int, int> result;
	for (long long p = 2; p <= n / p; ++p) {
		if (n % p == 0) {
			int exponent = 0;
			do {
				n /= p;
				++exponent;
			} while (n % p == 0);
			result[p] = exponent;
		}
	}
	if (n > 1) {
		result[n]=1;
	}
	return result;
}

bool isPrime(int n, int m) {
	if (n == 1 || m == 1) return true;
	int index = 2;
	while (index <= n && index <= m) {
		if (n % index == 0 && m % index == 0) return true;
		index++;
	}
	return false;
}

bool isPrimPythTriple(std::vector<int> arr) {
	int c = *std::max_element(arr.begin(), arr.end()), sum=0,counter=0;//El * des-referencia el apuntador del iterados max_element
	for (int& n : arr) if (n != c) sum += n * n;
	if (sum == c * c) {
		for (int i = 0; i < arr.size() - 1;i++) {
			if (isPrime(arr[i], arr[i + 1])) { counter++; }
		}
	}
	else return false;
	if (counter > 0) return false;
	return true;
}
//Team team("Manchester United", 30, 3, 5, 88, 20);


struct Team { 
	std::string name;int wins, loss, draws, scored, conceded;
	Team(std::string n, int w, int l, int d, int s, int c) :
		name(n), wins(w), loss(l), draws(d), scored(s), conceded(c) {} };

std::string champions(const std::vector<Team>& teams) {
	int record = 0, recordPoint = 0;
	std::string result = "";
	for (const auto team : teams) {
		if (team.wins * 3 + team.draws > record) {
			record = team.wins * 3 + team.draws;
			recordPoint = team.scored - team.conceded;
			result = team.name;
		}
		else if (team.wins * 3 + team.draws == record) {
			if (team.scored - team.conceded > recordPoint) {
				recordPoint = team.scored - team.conceded;
				result = team.name;
			}
		}
	}
	return result;
}

#include <vector>
int minLength(const std::vector<int>& values, int n) { 
	int score = values.size()+1;
	for (int index = 0; index < values.size();index++) {
		int sum = values[index];
		if (sum > n) score = 1;
		else {
			for (int jndex = index + 1; jndex < values.size();jndex++) {
				sum += values[jndex];
				if (sum > n) 
				{
					score = jndex - index + 1;
					break;
				}
			}
		}
	}
	if (score == values.size() + 1) {
		return -1;
	}else return score;
}

std::string kthBinary(int n, int k) {
	std::vector<std::vector<int>> bin = { { 0 } };
	for (int i = 1; i < pow(2, n); i++) {
		int x = i;
		std::vector<int> bina;
		while (x > 0) {
			bina.push_back(x % 2);
			x /= 2;
		}
		bin.push_back(bina);
	}
	std::sort(bin.begin(), bin.end(),
		[](const std::vector<int>& a, const std::vector<int>& b) {
			const int unosA = std::accumulate(a.begin(), a.end(), 0);
			const int unosB = std::accumulate(b.begin(), b.end(), 0);

			if (unosA != unosB)
				return unosA > unosB;  // más unos primero

			auto inicioA = std::find_if(a.begin(), a.end(), [](int bit) { return bit != 0; });
			auto inicioB = std::find_if(b.begin(), b.end(), [](int bit) { return bit != 0; });

			const auto largoA = std::distance(inicioA, a.end());
			const auto largoB = std::distance(inicioB, b.end());

			if (largoA != largoB)
				return largoA < largoB;  // menor valor primero

			return std::lexicographical_compare(inicioA, a.end(), inicioB, b.end());
		});
	std::vector<std::string> result;
	for (const auto& binar : bin) {
		std::string s = "";
		for (int n : binar) {
			s += std::to_string(n);
		}
		std::reverse(s.begin(), s.end());
		result.push_back(s);
	}
	return "0b" + result[k - 1];
}

#include <string>
#include <sstream>
std::vector<std::string> split(const std::string& texto, char separador) {
	std::stringstream ss(texto);
	std::string parte;
	std::vector<std::string> resultado;

	while (std::getline(ss, parte, separador)) {
		resultado.push_back(parte);
	}

	return resultado;
}
std::string reverseSort(const std::string& sentence) {
	std::vector<std::string> Words = split(sentence, ' ');
	std::sort(Words.begin(), Words.end(),
		[](std::string a, std::string b) {
			if (a.length() > b.length()) {
				return true;
			}
			else if (a.length() == b.length()) {
				std::string textoA = a, textoB = b;
				std::transform(textoA.begin(), textoA.end(), textoA.begin(),
					[](unsigned char c) {
						return static_cast<char>(std::tolower(c));
					});
				std::transform(textoB.begin(), textoB.end(), textoB.begin(),
					[](unsigned char c) {
						return static_cast<char>(std::tolower(c));
					});
				return textoA > textoB;
			}
			else {
				return false;
			}
		});
	std::string resultado;
	for (const auto& parte : Words) 	resultado += (parte + " ");
	return resultado.substr(0, resultado.size() - 1);
}


std::vector<std::vector<int>> matrixMult(const std::vector<std::vector<int>>&a, const std::vector<std::vector<int>>& b) { 
	std::vector<std::vector<int>> c = { {0,0},{0,0} };
	for (int i = 0; i < 2;i++) {
		for (int j = 0; j < 2;j++) {
			for (int i2 = 0;i2 < 2;i2++) c[i][j] += a[i][i2]*b[i2][j];
		}
	}
	return c;
}


bool isAlternating(int num) {
	if (num <= 0) return false;
	bool flag1 = (num % 10) % 2 == 0;
	num /= 10;
	while (num > 0) {
		bool flag2 = ((num % 10) % 2 == 0);
		if (flag1 == flag2) return false;
		flag1 = flag2;
		num /= 10;
	}
	return true;
}

bool isHappy(int n) { 
	int sum = 0;
	while (n >= 9) {
		const int steps = std::log10(n);
		for (int i = 0; i <= steps; i++) {
			sum += (n % 10) * (n % 10);
			n /= 10;
		}
		n = sum, sum = 0;
	}
	return n==1;
}

int main()
{
	//isPrimPythTriple({ 4, 5, 3 });
	//champions(std::vector<Team>{
	//	Team("Manchester United", 30, 3, 5, 88, 20),
	//		Team("Arsenal", 24, 6, 8, 98, 29),
	//		Team("Chelsea", 22, 8, 8, 98, 29)
	//	});// ➞ "Manchester United"
	//	minLength({1,2,2,6,5,5,11 }, 10);
	//	std::cout <<kthBinary(3, 5) << std::endl;  // "0b1"
	//	std::cout<<reverseSort("You've rocked the pragmatic world in the making!") << std::endl ;//⟞ "pragmatic making! You've rocked world the the in"
	//	matrixMult(std::vector<std::vector<int>>{std::vector<int>{4, 2}, std::vector<int>{3, 1}}, std::vector<std::vector<int>>{std::vector<int>{5, 6}, std::vector<int>{3, 8}}); // std::vector<std::vector<int>>{std::vector<int>{26, 40}, std::vector<int>{18, 26}}
	//	isAlternating(123);
	isHappy(139);
	isHappy(67);
	isHappy(89)   ;
	isHappy(1327) ;
	isHappy(2871) ;
	isHappy(3970) ;

}

