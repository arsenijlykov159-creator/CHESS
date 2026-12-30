#if !defined(SUPPORT_H)
#define SUPPORT_H

#include <iostream>
#include <numeric>
#include <string>




namespace Support {

	std::string getMoveFromUser();

	enum class Choice {
		AgainstBot,
		WithOneSelf,
		//AgainstFriend,
		max_choice,
	};

	Choice getMode();

	int getComplexity();

	bool wannaAgain();

}





#endif // SUPPORT_H