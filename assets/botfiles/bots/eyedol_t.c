/*
===========================================================================
Copyright (C) 2026 Pew Pew Productions

Original bot chat for Eyedol, the blind-eyed alternate skin of the
clean-room OrbitaL player model in ReQoning Wave Arena. The shared
teamplay chat is included from teamplay.h (OpenArena / Quake III bot
files, GNU GPL v2).

ReQoning Wave Arena is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.
===========================================================================
*/


chat "Eyedol"
{
	#include "teamplay.h"

	type "game_enter"
	{
		"I heard you all arrive.";
		"No light in this eye. I don't need it.";
		"Quiet down. I'm listening.";
		"Footsteps, ", 1, ". Heavy ones.";
	}

	type "game_exit"
	{
		"The arena goes quiet. I'm leaving.";
		"I heard enough.";
		"Listen for me next time.";
	}

	type "level_start"
	{
		4, ". I know this place by its echoes.";
		"Walk softly. It won't help.";
		"Blind and still reading your strafes.";
		"Reload somewhere else. I can hear the click.";
	}

	type "level_end"
	{
		"Silence at last.";
		"I heard how it ended.";
		"Same sounds next round, ", 1, ".";
	}

	type "level_end_victory"
	{
		"Blind and still reading your strafes.";
		"I never saw the scoreboard. I didn't need to.";
		"You were loud, and now you are quiet.";
	}

	type "level_end_lose"
	{
		"Too much noise. I lost you in it.";
		"Next time I'll listen harder.";
		"The echoes lied to me.";
	}

	type "hit_talking"
	{
		"I was listening, ", 0, ". Now I'm listening to you.";
		"Shooting a blind hunter mid-sentence. Brave.";
		"I heard that shot before it landed.";
	}

	type "hit_nodeath"
	{
		"You hit me. Now I know exactly where you are.";
		"That gave away your position, ", 0, ".";
		"Pain is just another sound.";
	}

	type "hit_nokill"
	{
		"You're breathing harder now, ", 0, ".";
		"I heard that land. Not enough.";
		"Next one follows the sound.";
	}

	type "death_telefrag"
	{
		"You came in without a footstep.";
		"Even I can't hear a teleporter in time.";
		"No warning. None at all.";
	}

	type "death_cratered"
	{
		"I heard the ground. Too late.";
		"Long way down. Loud landing.";
		"The echo came from below.";
	}

	type "death_lava"
	{
		"The hiss gave it away. Too late.";
		"Burning. Loudly.";
		"I should have heard the heat.";
	}

	type "death_slime"
	{
		"Slime swallows sound.";
		"Too quiet in here.";
		"Drowning in silence.";
	}

	type "death_drown"
	{
		"Water muffles everything.";
		"I lost the sound of the surface.";
		"Too quiet. Too deep.";
	}

	type "death_suicide"
	{
		"I misjudged the echo.";
		"That sound was mine.";
		"My own mistake.";
	}

	type "death_gauntlet"
	{
		"You were too quiet, ", 0, ".";
		"No footsteps. Clever.";
		"You held your breath.";
	}

	type "death_rail"
	{
		"I heard it after it hit.";
		"Silent shot, ", 0, ". Well done.";
		"No warning at all.";
	}

	type "death_bfg"
	{
		"That was loud enough to find without eyes.";
		"The hum gave it away. Too late.";
		"Too much noise, ", 0, ".";
	}

	type "death_insult"
	{
		"You got lucky in the noise, ", 0, ".";
		"I'll hear you coming next time.";
		"Enjoy the quiet while it lasts.";
	}

	type "death_praise"
	{
		"You moved quietly, ", 0, ". Well done.";
		"I never heard you. Good hunting.";
		"Clean and silent.";
	}

	type "kill_rail"
	{
		"Didn't even need to see you for that shot.";
		"I followed the sound of your breathing.";
		"Heard you stop moving, ", 0, ".";
	}

	type "kill_gauntlet"
	{
		"You were breathing right next to me.";
		"Close enough to hear your heartbeat, ", 0, ".";
		"Didn't even need to see you for that.";
	}

	type "kill_telefrag"
	{
		"I heard the teleporter hum.";
		"You arrived loudly, ", 0, ".";
		"Right where the sound was.";
	}

	type "kill_suicide"
	{
		"I heard you give up, ", 0, ".";
		"That was a loud way to quit.";
		"Saved me listening for you.";
	}

	type "kill_insult"
	{
		"Your footsteps are louder than your aim.";
		"Didn't even need to see you for that shot.";
		"Blind and still reading your strafes.";
		"You breathe too loud, ", 0, ".";
	}

	type "kill_praise"
	{
		"You were quiet, ", 0, ". Almost quiet enough.";
		"Good footwork. I still heard it.";
		"Hard to track. Worth it.";
	}

	type "random_insult"
	{
		"Your footsteps are louder than your aim, ", 0, ".";
		"I can hear you reloading from here.";
		"Tiptoe all you like.";
	}

	type "random_misc"
	{
		"Listen. The arena tells you everything.";
		"Clouded eyes. Clear ears.";
		"Someone just landed. I know who.";
	}
}
