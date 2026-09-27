#ifndef TIMEWIZARD_H
#define TIMEWIZARD_H

#include <cstdint> 
#include <SDL3/SDL.h>

inline double deltaTime = 0.0;
class TimeWizard {
		public:
				uint64_t prevTime = 0;
		    uint64_t curTime = 0;
    
		    uint64_t frameCount = 0;
		    uint64_t fpsTimerNS = 0;
		    double curFPS = 0.0;
    
		    static constexpr uint64_t NS_PER_SECOND = 1000000000ULL;
		    static constexpr uint32_t TARGET_FPS = 60;
		    static constexpr uint64_t TARGET_FRAME_TIME_NS = NS_PER_SECOND / TARGET_FPS;

				TimeWizard();
				double getCurTime();
		    void frameCap();
		    void print();
};

#endif
