#include <iostream>
#include <map>
#include <ostream>
#include <string>

using namespace std;

static string order = "roygbv";
static map<char, int> offsets = {{'r', 0}, {'o', 1}, {'y', 2},
                                 {'g', 3}, {'b', 4}, {'v', 5}};

int solve(string program) {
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

  int distance = solve(program);

  cout << "Total distance travelled during program: " << distance << endl;

  return 0;
}
