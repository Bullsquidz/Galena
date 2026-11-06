#include "timeWizard.h"

TimeWizard::TimeWizard() {
    prevTime = SDL_GetTicksNS();
    curTime = prevTime;
}

double TimeWizard::getCurTime() {
    curTime = SDL_GetTicksNS();
    
    uint64_t elapsedNS = curTime - prevTime;
    prevTime = curTime;

    deltaTime = static_cast<double>(elapsedNS) / static_cast<double>(NS_PER_SECOND);

    fpsTimerNS += elapsedNS;
    frameCount++;

    if (fpsTimerNS >= NS_PER_SECOND) {
        curFPS = static_cast<double>(frameCount) / (static_cast<double>(fpsTimerNS) / static_cast<double>(NS_PER_SECOND));
       
        frameCount = 0;
        fpsTimerNS -= NS_PER_SECOND;
		}

		return curFPS;
}

void TimeWizard::print() {
    SDL_Log("FPS: %.2f", curFPS);
}

void TimeWizard::frameCap() {
    uint64_t frameTimeNS = SDL_GetTicksNS() - curTime;

    if (frameTimeNS < TARGET_FRAME_TIME_NS) {
        uint64_t delayNS = TARGET_FRAME_TIME_NS - frameTimeNS;

        if (delayNS > 2000000ULL) {
            SDL_DelayNS(delayNS - 1500000ULL);
        }

				//IM GONNA SPIN AROUND ROUND BABY RIGHT ROUND.
        while ((SDL_GetTicksNS() - curTime) < TARGET_FRAME_TIME_NS) {
            SDL_DelayNS(100000);}
    }
}
