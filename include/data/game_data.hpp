#pragma once

#include "data/icy_data.hpp"
#include "data/cold_data.hpp"
#include "data/regular_data.hpp"
#include "data/hot_data.hpp"
#include "data/fiery_data.hpp"

/*
 * Was created to generalize and make a more gpu-wide
 * data. You could use it for ANY type of game entity, 
 * as blocks, enemies, player, sky.
 *
 * I separated in generic_data, entity_data and visual_data:
 * generic_data is the cpu data, imagine the life and power of an enemy
 * entity_data is the math data, like size and position
 * visual_data is the matrix manipulated by the cpu data entity_data
*/
