#ifndef ACE3_SCENES_H
#define ACE3_SCENES_H

typedef int (*SceneStep)(void);

typedef struct {
    SceneStep *steps;
    int overlay;
    int loadAddress;
    int heapStart;
} GameScene;

#ifdef REGION_INTERNATIONAL
extern GameScene gameScenes[10];
#else
extern GameScene gameScenes[9];
#endif
extern SceneStep stageSceneHandlers[18];
extern SceneStep streamSceneHandlers[4];
extern SceneStep menuStreamHandlers[2];

#if defined(__clang__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(GameScene) == 16, "scene descriptor stride");
_Static_assert(__builtin_offsetof(GameScene, heapStart) == 12, "initial heap cursor");
#endif

#endif
