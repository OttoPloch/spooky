#include "random.hpp"

Random::Random() : gen( 717 ) {}

Random::Random( int seed ) : gen( seed ) {}

int Random::getRandInt( int min, int max )
{
  std::uniform_int_distribution<int> dist( min, max );

  return dist( gen );
}
