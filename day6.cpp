


#include <algorithm>
#include <cmath>
#include <fstream>
#include <queue>
#include <set>
#include <unordered_map>
#include <vector>
#include <iostream>


class Solution
{
	
	std::unordered_map<int, std::vector<int>> map;
	std::unordered_map<int, std::vector<int>> dist2corners;
	
	public:
		void load_line(std::string line){
			int key, prev, ind, value;
			
			ind = line.find('-');
			key = std::stoi(line.substr(0, ind));
			prev = ind;	
			
			while((ind = line.find(',', prev+1)) != std::string::npos)
			{
				int value = std::stoi(line.substr(prev+1, ind - prev - 1));
				map[key].push_back(value);
				map[value].push_back(key);

				prev = ind;
			}
		
			value = std::stoi(line.substr(prev+1));
			map[key].push_back(value);
			map[value].push_back(key);
		}

		void print_map()
		{
			for (auto k = map.begin(); k != map.end(); k++)
			{
				std::cout << k->first << " ->" <<  " ";
				for (const int& i: k->second)
				{
					std::cout << i << " ";
				}
				std::cout << std::endl;
			}
		}


		int bfs_for_corner(int src) 
		{
			int n = map.size() + 1;
			std::unordered_map<int, bool> vis;
			std::unordered_map<int, int>  dist;

			std::queue<int> q;

			vis[src] = true;
			dist[src] = 0;
			q.push(src);

			while(!q.empty())
			{
				int cur = q.front();
				q.pop();
				for (int x : map[cur])
				{
					if (!vis[x])
					{
						vis[x] = true;
						dist[x] = dist[cur] + 1;
						dist2corners[x].push_back(dist[x]);
						q.push(x);
					}
				}
			}
			return 1;
		}

		void solve_part1(void)
		{
			print_map();
			for (const auto& k: map)
			{
				if (k.second.size() == 2) 
					bfs_for_corner(k.first);
			}
			
			int p = -1, ans = -1;
			for (const auto& k: dist2corners)
			{

				int m = *std::max_element(k.second.begin(), k.second.end());
				if (ans == -1 || p > m)
				{
					p = m;
					ans = k.first;
				}
			}

			std::cout << ans << "\n";
		}

		void solve_part2(void)
		{
			print_map();
			for (const auto& k: map)
			{
				if (k.second.size() == 2) 
					bfs_for_corner(k.first);
			}
			
			int p = -1, ans = -1;
			for (const auto& k: dist2corners)
			{

				int m = *std::max_element(k.second.begin(), k.second.end());
				if (ans == -1 || p > m)
				{
					p = m;
					ans = k.first;
				}
			}

			std::cout << ans << "\n";
		}
};


int main()
{
	std::fstream f("input/day6_input.txt");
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
