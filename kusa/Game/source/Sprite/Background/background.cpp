#include "background.h"
Background& Background::instance() {
	static Background background;
	return background;
}