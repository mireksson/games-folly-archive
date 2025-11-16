#include "folly.h"

int	main(int argc, char* argv[])
{
	folly game(argc, argv);
	return game.exitCode();
}