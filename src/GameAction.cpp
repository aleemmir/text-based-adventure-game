/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include <iostream>

#include "GameController.hpp"
#include "GameAction.hpp"
#include "NPCBase.hpp"
#include "PuzzleBase.hpp"

using std::cout;

bool LookAround::action(GameActionContext* context) {
  context->commands.look(context->player.getCurrentRoom());
  return true;
}

bool EnterRoom::action(GameActionContext* context) {
  context->commands.enterAnotherRoom(&context->player);
  return true;
}

bool TalkToNPC::action(GameActionContext* context) {
  NPCBase* roomNPC = context->player.getCurrentRoom()->getNPC();
  if (!roomNPC) {
    cout << "There is no NPC here to talk to.\n";
    return true;
  }

  std::cout << roomNPC->getName() << ": ";
  roomNPC->speak();
  cout << "Would you like to try my puzzle?\n" << std::endl;

  // Fix magic number
  context->gamePresenter.printPuzzleChoice();
  int puzzleChoiceCount = context->gamePresenter.getPuzzleChoiceCount();
  const int puzzleChoice = context->userInput.validateInput(puzzleChoiceCount);

  if (puzzleChoice == 1) {
    roomNPC->onPuzzleAccepted(&context->player);
    if (context->player.getIsAlive() == false) {
      return true;
    }

    context->controller.playPuzzle();

    PuzzleBase* roomPuzzle =
        context->player.getCurrentRoom()->getPuzzle();
    if (roomPuzzle && roomPuzzle->getIsSolved()) {
      roomNPC->giveItem(&context->player);
    }
  }

  return true;
}

bool UseItemInInventory::action(GameActionContext* context) {
  context->commands.useItemInInventory(&context->player);
  return true;
}

bool Help::action(GameActionContext* context) {
  context->gamePresenter.printHelp();
  return false;
}
