#include <iostream>
#include <map>
#include <ostream>
#include <string>

using namespace std;

static string order = "roygbv";
static map<char, int> offsets = {{'r', 0}, {'o', 1}, {'y', 2},
                                 {'g', 3}, {'b', 4}, {'v', 5}};
map<char, int> remainingCounts = {{'r', 0}, {'o', 0}, {'y', 0},
                                  {'g', 0}, {'b', 0}, {'v', 0}};

char nextOptimal(char current) {
  int currentIdx = offsets[current];
  char nextOptimal;

  for (int i = 6; i >= 1; i--) {
    char check = order[(currentIdx + i) % 6];
    if (remainingCounts[check] > 0) {
      nextOptimal = check;
      break;
    }
  }

  return nextOptimal;
}

string solve(string program) {
  string optimalProgram;

  // Find how many of each we can use
  int n = program.length();
  for (int i = 0; i < n; i++) {
    remainingCounts[program[i]] += 1;
  }

  int count = program.length();
  char current = 'r';

  while (count > 0) {
    char nextOptimalChar = nextOptimal(current);
    optimalProgram += nextOptimalChar;
    remainingCounts[nextOptimalChar] -= 1;
    current = nextOptimalChar;
    count--;
  }

  return optimalProgram;
}

int distance(string program) {
  int n = program.length();
  int distance = 0;
  int position = 0; // Start at "r" which is idx 0

  for (int i = 0; i < n; i++) {
    int targetPositionIdx = offsets[program[i]];
    int positionIdx = position % order.length();

    int additionalDistance =
        ((targetPositionIdx - positionIdx + order.length()) % order.length() ==
         0)
            ? order.length()
            : (targetPositionIdx - positionIdx + order.length()) %
                  order.length();

    position = targetPositionIdx;
    distance += additionalDistance;
  }

  return distance;
}

int main(int argc, char *argv[]) {
  const string program =
      "vvbbyobvroovbrvbyvrbbovobrybvbrvoyorrvbrvroybyoyyvyvrooyoyrobrrrboyvoryb"
      "ybyvbobyoyyvboybbrrobvboyorrovyyobrybovbovrvbvbvvbboyrbvyrbvvoybybvbroby"
      "vvrvovooyyboovybbvyrbovrvyvvbvvvvbrboborvrbbvvbybovoryoboobyvvyvbvryyooo"
      "orbovbovorbrbrybrovbrbbyvrbbvbbyvboororrbobbyororryrovbobbovobyroybryvvy"
      "bbbrybvobyvoyyrrbrvbroovryoybroybvybbbbryvoborbvbboovboovrrvvbbyorbboyvr"
      "oorobyobyovyrboboyvbvyrvroyyvyvvovrvvvbbvbbbbvbobvvrbroyooryobvoyvyovroy"
      "ybvyyyoovvborbobyrorrbrryvyyyvovvvyvbbyrrvoybobyrobobbobvyovvryvvbbobrrb"
      "rbyybooorbboybbrryvvrbbbovyyvvbboobbrvrvobvyvvvrvbrrvvyobyvvrbboyoobobyv"
      "yybvoyoobrbvbrrvrbrvbyyyyvrrbyovovvbobyoobvoyrryrryorvrvvbboboyyvobrvybv"
      "ovovbryyyoobrvrybbryrrbrorvvrvoorbboyooyrvboyooooyoyrorboybbbbbbyvvrrrov"
      "byybvryoryovvvrbbbbrbrryooryryobvbvvvybbbbrrrrbbooobrbyobybbboyoryrvobry"
      "boyvbryorrbryoyrrvoyyvbvoyvbvyoyvrbooorvbryoooorvrobobbbrybyvyovvoyyyvob"
      "oybyorrooyyvvvobyoybovvborrvyvvbbyvybryooobyvyobbyrbv";

  string rearranged = solve(program);
  int newDistance = distance(rearranged);

  cout << "Optimal rearranged program: " << rearranged << endl;
  cout << "Distance covered: " << newDistance << endl;

  return 0;
}
