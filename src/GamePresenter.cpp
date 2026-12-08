/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#include "GamePresenter.hpp"

#include <iostream>

void GamePresenter::displaySpawned() {
  std::cout << "\n"
            << "You have spawned in the lobby!"
            << "\n";
}

void GamePresenter::displaySpawnInstructions() {
  std::cout << "Welcome to our text based adventure game!" << "\n"
            << "Win the game by collecting 3 different items, which will allow "
               "you to attempt the end puzzle in the lobby."
            << "\n"
            << "Complete the lobby puzzle to complete the game!" << "\n";
}

void GamePresenter::printPuzzleChoice() {
  std::cout << "1) Attempt Puzzle\n"
            << "2) Maybe later\n";
}

void GamePresenter::printCommandChoices() {
  std::cout << "\n-------Command List-------";
  std::cout << "\n1) look around the room\n"
            << "2) enter a new room\n"
            << "3) talk to npc\n"
            << "4) Use item in inventory\n"
            << "5) Help\n"
            << "\n";
}

void GamePresenter::printPromtUserForInput() {
  std::cout << "Enter a number matching the command you to do: " << "\n";
}

void GamePresenter::printPlayerDied() {
  std::cout << "\nYou have 0 hearts left!" << "\n";
  std::cout << "You died" << "\n";
}

void GamePresenter::printGameOver() { std::cout << "\n\nGAME OVER!\n\n" << ""; }

void GamePresenter::printNotAllowedToAttemptEndPuzzle() {
  std::cout << "You need at least 3 items in your inventory to play this "
               "puzzle.\n";
}

void GamePresenter::printhasSufficientInventorySize() {
  if (displayedPrinthasSufficientInventorySize == false) {
    std::cout << "\n"
              << "Player has aquired enough items to attempt the final puzzle!"
              << "\n";
    displayedPrinthasSufficientInventorySize = true;
  }
}

void GamePresenter::printHelp() {
  std::cout << "Help:" << "\n";
  displaySpawnInstructions();
  // printCommandChoices();
}

void GamePresenter::clearScreen() {
  std::cout << "\033[H\033[2J\033[3J" << std::flush;
}

int GamePresenter::getPuzzleChoiceCount() {
  return puzzleChoiceCount;
}
