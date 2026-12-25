#include <globaldefs.h>
#include "Combat/MenuNodeChain.h"
#include "Filesystem/BackgroundLoader.h"

struct BackgroundLoader;

// USA: CancelMenuLayout_0207f8bc
extern "C" ARM void CancelMenuLayout_0207f8bc(MenuLayout_0207f7f0 *menuLayout) {
	if (menuLayout->pacLoadTaskId_1c_ >= 0) {
		BackgroundLoader *loader = BackgroundLoader::GetInstance();
		loader->RemoveTask(menuLayout->pacLoadTaskId_1c_);
	}

#if !defined(jpn)
	for (int i = 0; i < 3; i++) {
		BackgroundLoader *loader = BackgroundLoader::GetInstance();
		int taskId = menuLayout->loadTaskIds_20_[i];
		if (taskId >= 0) {
			loader->RemoveTask(taskId);
		}
	}
#endif

	ResetMenuLayout_0207f84c(menuLayout);
}
