
#include <string.h>
#include <iostream>
#include <unordered_map>
#include <fstream>

class Solution 
{

   const std::unordered_map<char, int> map = 
   {
      {'r' , 0},
      {'o' , 1},
      {'y' , 2},
      {'g' , 3},
      {'b' , 4},
      {'v' , 5}
   };
   
   const std::unordered_map<int, char> positions = 
   {
      {0, 'r'},
      {1, 'o'},
      {2, 'y'},
      {3, 'g'},
      {4, 'b'},
      {5, 'v'}
   };

   public:
      void solve_part1(std::string input) 
      {
         int dist = 0;
         char pos = 'r';
         for (const char& c: input){
            if (map.at(pos) < map.at(c))
            {
               dist += map.at(c) - map.at(pos);
               pos = c;
            } else 
            {
               dist += 6 - map.at(pos) + map.at(c);
               pos = c;
            }
         }

         std::cout << dist << "\n";
      }


      void solve_part2(std::string input)
      {
         char pos = 'r';
         int dist = 0;
         std::string seq = "";

         std::unordered_map<char, int> m;
         for (const char& c: input) {
            m[c]++;
         }
         
         for (const char& c: input)
         {
            if (m[pos] > 0) {
               dist += 6;
               m[pos]--;
               seq += pos;
               continue;;
            } 
         
            bool flag = false;
            for (int i = map.at(pos); i > 0; i--)
            {
               char p = positions.at(i);
               if (m[p] > 0) {
                  dist += 6 - map.at(pos) + map.at(p);
                  m[p]--;
                  flag = true;
                  seq += p;
                  pos = p;
                  break;
               }
            }

            if (!flag) 
            {
               for (int i = 5; i >= 0; i--)
               {
                  const char p = positions.at(i);
                  if (m[p] > 0)
                  {
                     dist += map.at(p) - map.at(pos);
                     seq += p;
                     m[p]--;
                     pos = p;
                     break;
                  }
               }
            }
         }

         std::cout << dist << " " << seq << "\n";
      }
};

int main() {

   Solution sol;
   std::ifstream f("input/day2_input.txt");
   if (!f.is_open())
   {  
      std::cerr << "failed to open file\n";
      return 1;
   }

   std::string s;
   std::getline(f, s);

   sol.solve_part1(s);
   sol.solve_part2(s);

   return 0;
}


