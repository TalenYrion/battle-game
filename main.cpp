#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

class Fighter {
public:
  int health, numOfHeal = 0;
  int healingFlux = 17;
  std::string name;
  bool defending = false;

  Fighter(int h, std::string n) : health(h), name(n) {};

  bool heal() {
    if (numOfHeal >= 3) {
      std::cout << name << " dont have enough healing flux\n";
      return false;
    }

    health += healingFlux;
    if (health > 100) {
      health = 100;
    }
    numOfHeal++;
    std::cout << name << " has healed.\n";
    return true;
  }

  void damage(int attackP) {
    if (defending)
      attackP = attackP / 2;
    health -= attackP;
    if (health < 0) {
      health = 0;
    }
  }
  void defend() {
    defending = true;
    std::cout << name << " is defending\n";
  };
};

int main() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, 2);

  std::vector<std::string> aiMoves = {"attack", "heal", "defend"};
  int options;
  Fighter p(100, "player");
  Fighter a(100, "ai");
  while (p.health > 0 && a.health > 0) {
    int randomNum = dist(gen);
    std::cout << "\n\n1. Attack \n";
    std::cout << "2. Heal\n";
    std::cout << "3. defend\n";

    std::cout << "\n\n\nAi health: " << a.health << "     "
              << "player health: " << p.health << "\n";

    if (!(std::cin >> options)) {

      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "invlaid input";
      continue;
    }
    p.defending = false;
    switch (options) {
    case 1: {
      a.damage(27);
      std::cout << "player has attacked.\n";
      break;
    }
    case 2: {
      if (!p.heal()) {
        continue;
      }
      break;
    }
    case 3: {
      p.defend();
      break;
    }
    default: {
      std::cout << "invlaid input \n";
      continue;
    }
    }

    if (a.health <= 0) {
      break;
    }

    a.defending = false;
    std::string randomMove = aiMoves[randomNum];
    if (randomMove == "attack") {
      p.damage(27);
      std::cout << "ai has attacked.\n";
    } else if (randomMove == "heal") {
      if (!a.heal()) {
        a.defend();
        std::cout << "ai is defending.\n";
      }
    } else if (randomMove == "defend") {
      a.defend();
    }
  }

  if (p.health == 0 && a.health > 0) {
    std::cout << "\n ---Ai has won--- \n";
  } else if (a.health == 0 && p.health > 0) {
    std::cout << "\n ---player has won--- \n";
  } else if (a.health == 0 && p.health == 0) {
    std::cout << "\n ---Draw--- \n";
  }

  return 0;
}
