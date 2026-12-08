/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */

#ifndef GAMEACTION_H_INCLUDED
#define GAMEACTION_H_INCLUDED

class GameController;
class Command;
class GamePresenter;
class Player;
class UserInput;

struct GameActionContext {
  Player& player;
  Command& commands;
  UserInput& userInput;
  GamePresenter& gamePresenter;
  GameController& controller;
};

class GameAction {
 public:
  virtual ~GameAction() = default;
  virtual bool action(GameActionContext* context) = 0;
};

class LookAround : public GameAction {
 public:
  bool action(GameActionContext* context) override;
};

class EnterRoom : public GameAction {
 public:
  bool action(GameActionContext* context) override;
};

class TalkToNPC : public GameAction {
 public:
  bool action(GameActionContext* context) override;
};

class UseItemInInventory : public GameAction {
 public:
  bool action(GameActionContext* context) override;
};

class Help : public GameAction {
 public:
  bool action(GameActionContext* context) override;
};

#endif
