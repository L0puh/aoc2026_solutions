
#include <bits/stdc++.h>


class Solution 
{

	public:


		std::string generate(std::string prev, int step, int stop)
		{
			if (prev.length() >= stop) return prev;

			if (step > prev.length()){
				return prev;
			} 

			std::string n = prev.substr(step, step+1);
			
			std::reverse(n.begin(), n.end());
			return generate(prev + n, step+1, stop);
		}


		void solve_part1(std::string s, int start, int len)
		{

			std::string res = generate(s, 0, start+len);
			std::string ans = res.substr(start-1, len);

			std::cout << "ANSWER: " << ans << "\n";
		}

		void solve_part2(std::string s, int start, int len)
		{
			//TODO:
		}
};



int main() {
	//EXAMPLE
	std::string seed = "abcde"	;
	int st = 60, len = 8;

	// std::string seed = "vpfbcgqd";
	// int st = 1400, len = 16;

	Solution sol;
	sol.solve_part1(seed, st, len);
	sol.solve_part2(seed, st + 100000000000060, len);

	return 0;
}
