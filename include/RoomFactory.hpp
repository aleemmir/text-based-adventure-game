/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#ifndef ROOMFACTORY_H_INCLUDED
#define ROOMFACTORY_H_INCLUDED

#include <memory>
#include <vector>

#include "RoomBase.hpp"

/**
 * @brief An abstract factory for creating rooms.
 * @see RoomBase
 * @see LobbyRoomFactory
 * @see HealingRoomFactory
 * @see TimeRoomFactory
 * @see TriviaRoomFactory
 */
class RoomFactory {
 public:
  virtual ~RoomFactory() = default;

  // NOTE: I am aware creation of a single product is what the diagram shows.
  //       For this use case it is well suited to have it return multiple.
  /**
   * @brief Creates a specified number of rooms.
   * @param numberOfRooms The number of rooms to create.
   * @return A vector of shared pointers to the created rooms.
   */
  virtual std::vector<std::shared_ptr<RoomBase>> createRooms(
      int numberOfRooms) = 0;
  int makeRandomInt();
};

#endif
