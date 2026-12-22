// updateRace (src/race/update_race.cpp): the race's update, every frame. Light: the class is only named here.
#ifndef UPDATE_RACE_H
#define UPDATE_RACE_H

struct RaceTrack;

extern "C" {
void updateRace(RaceTrack* self, int frames);
}

#endif
