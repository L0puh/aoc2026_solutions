


#include <algorithm>
#include <cmath>
#include <fstream>
#include <queue>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <iostream>


struct vec {
	int x, y;
};

struct data 
{
	vec p;
	bool in_between;
	vec from;
	std::string A;
	std::string B;
};


class Solution
{

	std::unordered_map<std::string, vec> coord;
	std::unordered_map<std::string, data> other;
	public:
		
		void load_line(const std::string& line)
		{
			std::istringstream ss(line);

			std::string k;
			std::string word;

			ss >> k;

			std::string inst;
			std::getline(ss, inst);

			size_t start = inst.find_first_not_of(" \t");
			if (start == std::string::npos)
				return;

			inst = inst.substr(start);

			if (inst.find("is between") == 0)
			{
				std::string A, B, temp;

				ss.clear();
				ss.str(inst);

				ss >> word >> word >> A >> word >> B;
				other[k] = {
					.in_between = true,
					.A = A, .B = B
				};
			}
			else if (inst.find("is at") == 0)
			{
				int x, y;
				char comma;

				ss.clear();
				ss.str(inst);

				ss >> word >> word >> x >> comma >> y;

				coord[k] = {x, y};
			}
			else if (inst.find("is") == 0)
			{
				int x, y;
				char comma;
				std::string C;

				ss.clear();
				ss.str(inst);

				ss >> word >> x >> comma >> y >> word >> C;
				other[k] = {
					.in_between = false,
					.from = {x, y},
					.A = C
				};
			}
		}

		vec complete_instr(data instr)
		{
			if (instr.in_between)
			{
				std::string A = instr.A, B = instr.B;

				if (!coord.count(A)) 
				{
					if (!other.count(A)) 
					{
						std::cout << "something went wrong "<< A << " is not found\n";
						return {-1, -1};
					}
					coord[A] = complete_instr(other[A]);
				}
				if (!coord.count(B)) 
				{
					if (!other.count(B)) 
					{
						std::cout << "something went wrong "<< B << " is not found\n";
						return {-1, -1};
					}
					coord[B] = complete_instr(other[B]);
				}

				vec mid;
				mid.x = coord[A].x + coord[B].x;
				mid.y = coord[A].y + coord[B].y;
				return { mid.x / 2, mid.y / 2};
			} else 
			{
				std::string C = instr.A;
				if (!coord.count(C)){
					if (!other.count(C)) return {-1, -1};
					coord[C] = complete_instr(other[C]);

				}

				return {coord[C].x + instr.from.x, 
					coord[C].y + instr.from.y};
			}

			return {-1, -1};
		}

		void solve_part1(void)
		{

			std::string key = "SHOVEL";

			if (!coord.count(key))
			{
				data instr = other[key];
				vec c =  complete_instr(instr);
				coord[key] = c;
			}

			std::cout << coord[key].x << "," << coord[key].y << "\n";
		}

};


int main()
{
	std::fstream f("input/day7_input.txt");
	if (!f.is_open()) return 1;

	Solution sol;	
	std::string str;
	while(std::getline(f, str))
	{
		sol.load_line(str);
	}

	sol.solve_part1();

	return 0;
}
