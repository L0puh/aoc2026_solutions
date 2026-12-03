#include <cmath>
#include <fstream>
#include  <iostream>
#include <vector>


typedef struct 
{
   int x, y;
} pos;

class Solution 
{
   int explore_grid(std::vector<std::string> map, size_t n, size_t k, pos p)
   {
      int delta = 0;
      int count = 0;
      for (int x = p.x+1; x < n; x++) 
      {
         if (map[x][p.y] != '#') 
            continue;

         delta = x - p.x;
         if (p.y + delta >= k) 
            return count;

         if (map[x][p.y + delta] == '#' && map[p.x][p.y + delta] == '#') 
            count++;
      }

      return count;
   }
   
   int explore_diag(std::vector<std::string> map, size_t n, size_t k, pos p)
   {
      int count = explore_grid(map, n, k, p);

      int dy = 0;

      int t = std::max(n, k);
      for (int dy = 1; dy < t; dy++) 
      {
         for (int dx = 1; dx < t; dx++) 
         {
            if (p.x + dx >= 0 && p.x + dx < k &&
                  p.y + dy >= 0 && p.y + dy < n &&
                  p.x + dx + dy >= 0 && p.x + dx + dy < k &&
                  p.y + dy - dx >= 0 && p.y + dy - dx < n &&
                  p.x + dy >= 0 && p.x + dy < k &&
                  p.y - dx >= 0 && p.y - dx < n)
            {
               bool c1 = map[p.x + dx][p.y + dy] == '#';
               bool c2 = map[p.x + dx + dy][p.y + dy - dx] == '#';
               bool c3 = map[p.x + dy][p.y - dx] == '#';

               if (c1 && c2 && c3) count++;
            }

         }
      }


      return count;
   }



   public:

   void solve_part1(std::vector<std::string> map, size_t n, size_t k)
   {

      int count = 0;
      for (int x = 0; x < n; x++)
      {
         for (int y = 0; y < k; y++) 
         {
            if (map[x][y] != '#')
               continue;

            count += explore_grid(map, n, k, pos{x, y});
         }
      }

      std::cout << count << std::endl;
   }

   void solve_part2(std::vector<std::string> map, size_t n, size_t k)
   {
      int count = 0;
      for (int x = 0; x < n; x++)
      {
         for (int y = 0; y < k; y++) 
         {
            if (map[x][y] != '#')
               continue;

            count += explore_diag(map, n, k, pos{x, y});
         }
      }

      std::cout << count << std::endl;
   }
};


static int solve_examples(Solution sol) 
{
   std::fstream file("input/day3_example.txt");
   if (!file.is_open())
   {
      std::cerr << "failed to open the file\n";
      return 1;
   }

   std::string str;

   std::vector<std::string> map;
   while(std::getline(file, str))
   {
      if (!str.empty() && (str[0] == '#' || str[0] == '.')) {
         map.push_back(str);
         std::cout << "\t" << str << "\n";
      } else 
      {
         std::cout << "solving..." << map.size() << "x" ;
         std::cout << map[0].length() << ": ";
         sol.solve_part2(map, map.size(), map[0].length());
         map.clear();
         std::cout << "\n\n";
      }
   }

   file.close();
   return 0;
}

int main () {
   Solution sol;

   std::fstream file("input/day3_input.txt");

   solve_examples(sol);
   if (!file.is_open())
   {
      std::cerr << "failed to open the file\n";
      return 1;
   }

   std::string str;

   std::vector<std::string> map;
   while(std::getline(file, str))
   {
      if (str[0] == '#' || str[0] == '.') {
         map.push_back(str);
      }
   }

   std::cout << "solving..." << map.size() << "x" ;
   std::cout << map[0].length() << ": ";
   sol.solve_part2(map, map.size(), map[0].length());
   map.clear();
   std::cout << "\n\n";

   return 0;
}
