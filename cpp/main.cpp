//
//	Project		: Millenium Pong
//	Platform	: WIN32
//	Compiler	: MS Visual C++ 6
//
//	Author		: Miroslaw Marcinkowski aka Mirax
//	Created		: 2002-02-12
//	Modified	: 2002-02-24
//
//	Version		: 0.61 RC1

#pragma comment( lib, "SDL.lib" )

#include "SDL.h"
#undef main
#include <iostream>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <cstring>

using namespace std;

//////////////////////////////////////////////////////////////////////////////////////
// Constants
//////////////////////////////////////////////////////////////////////////////////////

const int
	// Video mode 
	GRAPH_VRES		= 800,
	GRAPH_HRES		= 600,
	GRAPH_CDEPTH	= 16,

	// Playgroung properties - where boll is allowed to move
	PG_HEIGHT		= GRAPH_HRES - 200,
	PG_WIDTH		= GRAPH_VRES,
	PG_X1			= 0,
	PG_Y1			= 100,
	PG_X2			= PG_X1 + PG_WIDTH,
	PG_Y2			= PG_Y1 + PG_HEIGHT,

	// Define some pad positions  PADL = LeftPad, PADR = RightPad
	// Pads only move vertical
	PAD_EDGE_OFFS	= 10, 
	PADL_MIN_Y		= PG_Y1,
	PADL_MAX_Y		= PG_Y2,
	PADR_MIN_Y		= PADL_MIN_Y,
	PADR_MAX_Y		= PADL_MAX_Y,

	// Define move keys for players & some action keys
	KEY_LP_UP		= SDLK_a,
	KEY_LP_DOWN		= SDLK_z,
	KEY_RP_UP		= SDLK_p,
	KEY_RP_DOWN		= SDLK_l,
	KEY_EXIT		= SDLK_ESCAPE,
	KEY_PAUSE		= SDLK_F5,
	KEY_RESTART		= SDLK_HOME,

	// Boll absolute speeds
	BOLL_MIN_XVEL	= 3,
	BOLL_MAX_XVEL	= 10,
	BOLL_MIN_YVEL	= 0,
	BOLL_MAX_YVEL	= 6,

	// Other
	PAD_SPEED		= 4,
	POINTS_TO_WIN	= 7,
	TIME_WAIT		= 5, 
	SEC_TO_SPEEDUP	= 15000,
	
	// Audio
	AUDIO_FREQ		= 22050,
    AUDIO_FORMAT	= AUDIO_S16,
    AUDIO_CHANNELS	= 2,
    AUDIO_SAMPLES	= 1024,        /* A good value for games */
	MAX_AUDIO_STREAMS	= 5,
	MAX_AUDIO_SLOTS		= MAX_AUDIO_STREAMS,

	AUDIO_LAUNCH	= 0,
	AUDIO_RUNAWAY	= 1,
	AUDIO_PAD		= 2,
	AUDIO_WALL		= 3,
	AUDIO_MUSIC		= 4;

//////////////////////////////////////////////////////////////////////////////////////
// Structers & function prototypes
//////////////////////////////////////////////////////////////////////////////////////

struct PongObject
{
	SDL_Rect m_kPos, m_kLastPos;
	SDL_Surface *m_pkImage, *m_pkBackground;
	bool m_bTransparent;
	int m_iXvel, m_iYvel;
	bool m_bHasBackground, m_bRestoreBackground;
};

struct Player
{
	PongObject m_kPad;
	unsigned int m_uiPoints;
};

struct AudioSlot
{
	unsigned char *m_pucBuffer;
	unsigned int m_uiPos, m_uiLen;
	bool m_bLoaded;
};

struct AudioStream
{
	SDL_AudioCVT m_kStream;
	bool m_bLoaded;
};

//////////////////////////////////////////////////////////////////////////////////////
// Global variables
//////////////////////////////////////////////////////////////////////////////////////

SDL_Surface 
	*g_pScreen, *g_pBackground, *g_pBoll, *g_pPad, *g_pBollScore;

PongObject	
	g_kBackground, g_kBoll;

Player 
	g_kLeftPlayer, g_kRightPlayer;

SDL_AudioSpec 
	g_kAudioSpec;

AudioStream
	g_aAudio[MAX_AUDIO_STREAMS];

AudioSlot 
	g_aAudioSlot[MAX_AUDIO_SLOTS];

bool 
	g_bQuit = false, g_bPaused = false, g_bNewGame = true, g_bNewRound = false, g_bBollSpeedUp = false;

//////////////////////////////////////////////////////////////////////////////////////
// Game functions
//////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////
// Graphic related functions
//////////////////////////////////////////////////////////////////////////////////////

// Load all needed BMP files
bool LoadImages()
{
	g_pBackground	= SDL_LoadBMP(".\\images\\bground.bmp");
	g_pBoll			= SDL_LoadBMP(".\\images\\boll.bmp");
	g_pPad			= SDL_LoadBMP(".\\images\\pad.bmp");
	g_pBollScore	= SDL_LoadBMP(".\\images\\boll_.bmp");

	if ((g_pBackground == NULL) ||
		(g_pBoll == NULL) ||
		(g_pPad == NULL) ||
		(g_pBollScore == NULL))
	{
		fprintf(stderr, "Unable to load game images: %s\n", SDL_GetError());
		return false;
	}

	SDL_SetColorKey(g_pBollScore, (SDL_SRCCOLORKEY | SDL_RLEACCEL), SDL_MapRGB(g_pBollScore->format,0,192,0) );
	return true;
}


// Free all screen buffers
void FreeImages()
{
	SDL_FreeSurface(g_pBackground);
	SDL_FreeSurface(g_pBoll);
	SDL_FreeSurface(g_pPad);
	SDL_FreeSurface(g_pBollScore);
	SDL_FreeSurface(g_kBoll.m_pkBackground);
	SDL_FreeSurface(g_kLeftPlayer.m_kPad.m_pkBackground);
	SDL_FreeSurface(g_kRightPlayer.m_kPad.m_pkBackground);
}

//////////////////////////////////////////////////////////////////////////////////////
// Game object related functions
//////////////////////////////////////////////////////////////////////////////////////

// Init all game objects
void InitGameObjects()
{
	g_kBackground.m_pkImage = g_pBackground;
	g_kBackground.m_bHasBackground = false;
	g_kBackground.m_bRestoreBackground = false;
	g_kBackground.m_kPos.x = 0;
	g_kBackground.m_kPos.y = 0;
	g_kBackground.m_kPos.w = g_kBackground.m_pkImage->w;
	g_kBackground.m_kPos.h = g_kBackground.m_pkImage->h;
	g_kBoll.m_bTransparent = false;

	g_kBoll.m_pkImage = g_pBoll;
	g_kBoll.m_pkBackground = SDL_LoadBMP(".\\images\\boll.bmp");
	g_kBoll.m_bHasBackground = false;
	g_kBoll.m_bRestoreBackground = true;
	g_kBoll.m_kPos.w = g_kBoll.m_pkImage->w;
	g_kBoll.m_kPos.h = g_kBoll.m_pkImage->h;
	g_kBoll.m_bTransparent = true;
	SDL_SetColorKey(g_kBoll.m_pkImage, (SDL_SRCCOLORKEY | SDL_RLEACCEL), SDL_MapRGB(g_kBoll.m_pkImage->format,0,192,0) );

	g_kLeftPlayer.m_kPad.m_pkImage = g_pPad;
	g_kLeftPlayer.m_kPad.m_pkBackground = SDL_LoadBMP(".\\images\\pad.bmp");
	g_kLeftPlayer.m_kPad.m_bHasBackground = false;
	g_kLeftPlayer.m_kPad.m_bRestoreBackground = true;
	g_kLeftPlayer.m_kPad.m_kPos.w = g_kLeftPlayer.m_kPad.m_pkImage->w;
	g_kLeftPlayer.m_kPad.m_kPos.h = g_kLeftPlayer.m_kPad.m_pkImage->h;
	g_kLeftPlayer.m_kPad.m_kPos.x = PG_X1 + PAD_EDGE_OFFS;
	g_kLeftPlayer.m_kPad.m_bTransparent = true;
	SDL_SetColorKey(g_kLeftPlayer.m_kPad.m_pkImage, (SDL_SRCCOLORKEY | SDL_RLEACCEL), SDL_MapRGB(g_kLeftPlayer.m_kPad.m_pkImage->format,0,192,0) );
		
	g_kRightPlayer.m_kPad.m_pkImage = g_pPad;
	g_kRightPlayer.m_kPad.m_pkBackground = SDL_LoadBMP(".\\images\\pad.bmp");
	g_kRightPlayer.m_kPad.m_bHasBackground = false;
	g_kRightPlayer.m_kPad.m_bRestoreBackground = true;
	g_kRightPlayer.m_kPad.m_kPos.w = g_kRightPlayer.m_kPad.m_pkImage->w;
	g_kRightPlayer.m_kPad.m_kPos.h = g_kRightPlayer.m_kPad.m_pkImage->h;
	g_kRightPlayer.m_kPad.m_kPos.x = PG_X2 - PAD_EDGE_OFFS - g_kRightPlayer.m_kPad.m_kPos.w;
	g_kRightPlayer.m_kPad.m_bTransparent = true;
	SDL_SetColorKey(g_kRightPlayer.m_kPad.m_pkImage, (SDL_SRCCOLORKEY | SDL_RLEACCEL), SDL_MapRGB(g_kRightPlayer.m_kPad.m_pkImage->format,0,192,0) );
}

// Paint desired object to screen buffer
void ShowObject(SDL_Surface *screen, PongObject *pPongObject, bool bForceUpdate )
{
	bool bHasMoved = ( ( (*pPongObject).m_kPos.x != (*pPongObject).m_kLastPos.x ) ||
					 ( (*pPongObject).m_kPos.y != (*pPongObject).m_kLastPos.y ) );
	if (bHasMoved)
			bForceUpdate = true;

	// Show only if object has moved
	if (bHasMoved)
	{
		// Write back overwritten area on the screen
		if ( (*pPongObject).m_bHasBackground )
		{
			SDL_BlitSurface((*pPongObject).m_pkBackground, NULL, screen, &(*pPongObject).m_kLastPos);
			SDL_UpdateRects(screen, 1, &(*pPongObject).m_kLastPos );
		}
		// Copy the area of the screen wich is about to written 
		// to the objects buffer
		if ( (*pPongObject).m_bRestoreBackground )
		{
			SDL_BlitSurface(screen, &(*pPongObject).m_kPos, (*pPongObject).m_pkBackground, NULL);
			(*pPongObject).m_bHasBackground = true;
		}
	}
	if (bForceUpdate)
	{
		// Copy and show
		SDL_BlitSurface((*pPongObject).m_pkImage, NULL, screen, &(*pPongObject).m_kPos);
		SDL_UpdateRects(screen, 1, &(*pPongObject).m_kPos );
		// Update last location
		(*pPongObject).m_kLastPos = (*pPongObject).m_kPos;
	}
}

//////////////////////////////////////////////////////////////////////////////////////
// Audio related functions
//////////////////////////////////////////////////////////////////////////////////////

// SDL_AUDIO callback function definition
void AudioCallBackFunction(void *unused, Uint8 *stream, int len)
{
	unsigned int ui, uiSize;
    for ( ui = 0; ui < MAX_AUDIO_SLOTS; ui++ ) 
	{
        uiSize = ( g_aAudioSlot[ui].m_uiLen - g_aAudioSlot[ui].m_uiPos );
        if (uiSize > static_cast<unsigned int>(len))
			uiSize = static_cast<unsigned int>(len);
        SDL_MixAudio(stream, &g_aAudioSlot[ui].m_pucBuffer[ g_aAudioSlot[ui].m_uiPos ], uiSize, SDL_MIX_MAXVOLUME);
        g_aAudioSlot[ui].m_uiPos += uiSize;
    } 
}

// Init audio playback quality & hardware
void InitAudio()
{
	g_kAudioSpec.freq = AUDIO_FREQ;
    g_kAudioSpec.format = AUDIO_FORMAT;
    g_kAudioSpec.channels = AUDIO_CHANNELS;
    g_kAudioSpec.samples = AUDIO_SAMPLES;       
    g_kAudioSpec.callback = AudioCallBackFunction;
    g_kAudioSpec.userdata = nullptr;
	SDL_OpenAudio(&g_kAudioSpec, NULL);
}

// Stop using audio hardware
void CloseAudio()
{
	SDL_CloseAudio();
}

// Check if an audio slot is empty or has stop playing
bool AudioSlotEmpty(unsigned int uiAudioSlotIndex)
{
	return (g_aAudioSlot[uiAudioSlotIndex].m_uiPos == g_aAudioSlot[uiAudioSlotIndex].m_uiLen);
}

// Play an audio stream from g_aAudio[ uiAudioStreamIndex ]
void PlayAudioStream(unsigned int uiAudioStreamIndex, bool bForceSlot = false , unsigned int uiSlot = 0)
{
	unsigned int ui = 0;
    // Find empty or finished slot
	if (bForceSlot)
		ui = uiSlot;
	else
	{
		while ( (g_aAudioSlot[ui].m_uiPos != g_aAudioSlot[ui].m_uiLen) && ( ui < MAX_AUDIO_SLOTS ) )
			ui ++;
	}
	// Copy audio audio stream to that slot
    if ( ui < MAX_AUDIO_SLOTS )
	{
		SDL_LockAudio();
		g_aAudioSlot[ui].m_pucBuffer = g_aAudio[uiAudioStreamIndex].m_kStream.buf;
		g_aAudioSlot[ui].m_uiLen = g_aAudio[uiAudioStreamIndex].m_kStream.len_cvt;
		g_aAudioSlot[ui].m_uiPos = 0;
		SDL_UnlockAudio();
		// Begin to play, play only once
		SDL_PauseAudio(0);
	}
}


// Load & preapre for playback all audio streams to g_aAudio[]
bool LoadSounds()
{
	SDL_AudioSpec kWaveSpec;
	unsigned char *pucWaveBuffer;
	unsigned int uiLen;
	bool bOk = true;
	void *pv;
	// Define wave files
	char *caFiles[5];
	char caFile0[] = ".\\sound\\launch.wav",
		 caFile1[] = ".\\sound\\away.wav",
		 caFile2[] = ".\\sound\\pad.wav",
		 caFile3[] = ".\\sound\\wall.wav",
		 caFile4[] = ".\\sound\\music.wav";
	//
	caFiles[0] = caFile0;
	caFiles[1] = caFile1;
	caFiles[2] = caFile2;
	caFiles[3] = caFile3;
	caFiles[4] = caFile4;
	for (int i = 0; i < MAX_AUDIO_STREAMS; ++i)
	{
		// Load wave files to memory / stream
		if (SDL_LoadWAV(caFiles[i], &kWaveSpec, &pucWaveBuffer, &uiLen) != NULL)
		{
			// Convert stream to desired playback quality, 
			// see InitAudio() and CONST definitions
			if ( SDL_BuildAudioCVT(&g_aAudio[i].m_kStream, 
					kWaveSpec.format, kWaveSpec.channels, kWaveSpec.freq, 
					g_kAudioSpec.format, g_kAudioSpec.channels, g_kAudioSpec.freq) == 1 )
			{
				//cvt.buf = malloc(uiLen * cvt.len_mult); // C-STYLE
				pv = malloc(uiLen * g_aAudio[i].m_kStream.len_mult);
				if (pv != NULL)
				{
					// "Advanced" typecast from void* to unsigned char*
					g_aAudio[i].m_kStream.buf = reinterpret_cast <unsigned char*> (pv);
					//
					memcpy(g_aAudio[i].m_kStream.buf, pucWaveBuffer, uiLen);
					g_aAudio[i].m_kStream.len = uiLen;
					SDL_ConvertAudio(&g_aAudio[i].m_kStream);
				}
				else
					bOk = false;
			}
			SDL_FreeWAV(pucWaveBuffer);
		}
		else
			bOk = false;
	}
	return bOk;
}

// Free all audio streams
void FreeSounds()
{
	for (int i = 0; i < MAX_AUDIO_STREAMS; i++)
	{
		if ( g_aAudio[i].m_bLoaded )
			free(g_aAudio[i].m_kStream.buf);
	}
}

//////////////////////////////////////////////////////////////////////////////////////
// Object movement functions
//////////////////////////////////////////////////////////////////////////////////////

// Move the pad up or down
void MovePad(PongObject *pPongPad)
{
	(*pPongPad).m_kPos.y += (*pPongPad).m_iYvel;
	// Corrent position
	if ((*pPongPad).m_kPos.y < PADL_MIN_Y)
		(*pPongPad).m_kPos.y = PADL_MIN_Y;
	if ((*pPongPad).m_kPos.y > PADL_MAX_Y - (*pPongPad).m_kPos.h)
		(*pPongPad).m_kPos.y = PADL_MAX_Y -(*pPongPad).m_kPos.h;
}

// Move the boll
void MoveBoll(PongObject *pBoll)
{
	(*pBoll).m_kPos.x += (*pBoll).m_iXvel;
	(*pBoll).m_kPos.y += (*pBoll).m_iYvel;
}

void ChangeBollYvelSpeed(PongObject *pBoll, PongObject *pPad)
{
	// Pad moving up
	if ((*pPad).m_iYvel < 0)
	{
		// Boll moving up - SPEED UP
		if ( ((*pBoll).m_iYvel <= 0) && ( (abs((*pBoll).m_iYvel) < BOLL_MAX_YVEL) ) )
			(*pBoll).m_iYvel--;
		// Boll moving down - SLOW DOWN
		else if ( ((*pBoll).m_iYvel >= 0) && ( (abs((*pBoll).m_iYvel) > BOLL_MIN_YVEL) ) )
			(*pBoll).m_iYvel--;
	}
	// Pad moving down
	else if ((*pPad).m_iYvel > 0)
	{
		// Boll moving up - SLOW DOWN
		if ( ((*pBoll).m_iYvel <= 0) && ( (abs((*pBoll).m_iYvel) > BOLL_MIN_YVEL) ) )
			(*pBoll).m_iYvel++;
		// Boll moving down - SPEED UP
		else if ( ((*pBoll).m_iYvel >= 0) && ( (abs((*pBoll).m_iYvel) < BOLL_MAX_YVEL) ) )
			(*pBoll).m_iYvel++;
	}
}

void MoveAllObjects()
{
	MovePad(&g_kLeftPlayer.m_kPad);
	MovePad(&g_kRightPlayer.m_kPad);
	MoveBoll(&g_kBoll);
}

//////////////////////////////////////////////////////////////////////////////////////
// Collision detection functions
//////////////////////////////////////////////////////////////////////////////////////

bool DetectBollHitsWall(PongObject *pBoll)
{
	bool bResult = false;
	// Detect wall hits
	if ((*pBoll).m_kPos.y <= PG_Y1)
	{
		// Correct position & change Y-move direction
		(*pBoll).m_kPos.y = PG_Y1;
		(*pBoll).m_iYvel = -(*pBoll).m_iYvel;
		bResult = true;
	}
	else if ((*pBoll).m_kPos.y >= PG_Y2 - (*pBoll).m_kPos.h)
	{
		// Correct position & change Y-move direction
		(*pBoll).m_kPos.y = PG_Y2 - (*pBoll).m_kPos.h;
		(*pBoll).m_iYvel = -(*pBoll).m_iYvel;
		bResult = true;
	}
	// Is it time to speedup the boll in X-move direction ?
	if (bResult && g_bBollSpeedUp)
	{
		if ( abs((*pBoll).m_iXvel) < BOLL_MAX_XVEL)
		{
			if ((*pBoll).m_iXvel > 0) 
				(*pBoll).m_iXvel++;
			else
				(*pBoll).m_iXvel--;
		}
		g_bBollSpeedUp = false;
	}
	return bResult;
}

bool DetectBollRunAway(PongObject *pBoll)
{
	bool bNewRound = false;
	// Detect boll collision - return true if new round
	// Add points to players
	if ((*pBoll).m_kPos.x < PG_X1)
	{
		g_kRightPlayer.m_uiPoints++;
		bNewRound = true;
	}
	else if ((*pBoll).m_kPos.x > PG_X2 - (*pBoll).m_kPos.w)
	{
		g_kLeftPlayer.m_uiPoints++;
		bNewRound = true;
	}
	return bNewRound;
}

bool DetectLeftPadCollision(PongObject *pBoll, PongObject *pLeftPad)
{
	bool bResult = false;
	// Detect collision - return true if new round
	if ( ((*pBoll).m_kPos.x < (*pLeftPad).m_kPos.x + (*pLeftPad).m_kPos.w ) &&
		 ((*pBoll).m_kPos.y + (*pBoll).m_kPos.h > (*pLeftPad).m_kPos.y) &&
		 ((*pBoll).m_kPos.y < (*pLeftPad).m_kPos.y + (*pLeftPad).m_kPos.h) )
	{
		// Turn boll & correct position
		(*pBoll).m_kPos.x = (*pLeftPad).m_kPos.x + (*pLeftPad).m_kPos.w;
		(*pBoll).m_iXvel = -(*pBoll).m_iXvel;
		ChangeBollYvelSpeed(pBoll, pLeftPad);
		bResult = true;
	}
	return bResult;
}

bool DetectRightPadCollision(PongObject *pBoll, PongObject *pRightPad)
{
	bool bResult = false;
	// Detect collision - return true if new round
	if ( ((*pBoll).m_kPos.x + (*pBoll).m_kPos.w > (*pRightPad).m_kPos.x ) &&
		 ((*pBoll).m_kPos.y + (*pBoll).m_kPos.h > (*pRightPad).m_kPos.y) &&
		 ((*pBoll).m_kPos.y < (*pRightPad).m_kPos.y + (*pRightPad).m_kPos.h) )
	{
		// Turn boll & correct position
		(*pBoll).m_kPos.x = (*pRightPad).m_kPos.x - (*pBoll).m_kPos.w;
		(*pBoll).m_iXvel = -(*pBoll).m_iXvel;
		ChangeBollYvelSpeed(pBoll, pRightPad);
		bResult = true;
	}
	return bResult;
}

bool DetectCollisions()
{
	bool bNewRound = false;
	// Detect collision - return true if new round
	bNewRound = DetectBollRunAway(&g_kBoll);
	if (bNewRound)
		PlayAudioStream(AUDIO_RUNAWAY);
	if (DetectBollHitsWall(&g_kBoll))
		PlayAudioStream(AUDIO_WALL);
	if ( (DetectLeftPadCollision(&g_kBoll, &g_kLeftPlayer.m_kPad)) ||
		 (DetectRightPadCollision(&g_kBoll, &g_kRightPlayer.m_kPad)) )
		PlayAudioStream(AUDIO_PAD);
	return bNewRound;
}

//////////////////////////////////////////////////////////////////////////////////////
// Game main functions
//////////////////////////////////////////////////////////////////////////////////////

// Check for MS_WINDOWS messages & keystrokes
void DetectEvents()
{
	SDL_Event kEvent;

	if ( SDL_PollEvent(&kEvent) )
	{
	switch (kEvent.type)
	{
		// System events
		case SDL_QUIT:
			g_bQuit = true;
			break;
		case SDL_ACTIVEEVENT:
			break;
		// Key down
		case SDL_KEYDOWN:
			switch( kEvent.key.keysym.sym )
			{
				case KEY_EXIT:
					g_bQuit = true;
					break;
				case KEY_RESTART:
					g_bNewGame = true;
					g_bPaused = false;
					break;
				case KEY_PAUSE:
					g_bPaused = !g_bPaused;
					break;
				case KEY_LP_UP:
					if (!g_bPaused)
						g_kLeftPlayer.m_kPad.m_iYvel = -PAD_SPEED;
					break;
				case KEY_LP_DOWN:
					if (!g_bPaused) 
						g_kLeftPlayer.m_kPad.m_iYvel = PAD_SPEED;
					break;
				case KEY_RP_UP:
					if (!g_bPaused) 
						g_kRightPlayer.m_kPad.m_iYvel = -PAD_SPEED;
					break;
				case KEY_RP_DOWN:
					if (!g_bPaused) 
						g_kRightPlayer.m_kPad.m_iYvel = PAD_SPEED;
					break;
			}
			break;
		// Key up
		case SDL_KEYUP:
		{
			switch( kEvent.key.keysym.sym )
			{
				case KEY_LP_UP:
					if ((!g_bPaused) && (g_kLeftPlayer.m_kPad.m_iYvel < 0))
						g_kLeftPlayer.m_kPad.m_iYvel = 0;
					break;
				case KEY_LP_DOWN:
					if ((!g_bPaused) && (g_kLeftPlayer.m_kPad.m_iYvel > 0))
						g_kLeftPlayer.m_kPad.m_iYvel = 0;
					break;
				case KEY_RP_UP:
					if ((!g_bPaused) && (g_kRightPlayer.m_kPad.m_iYvel < 0)) 
						g_kRightPlayer.m_kPad.m_iYvel = 0;
					break;
				case KEY_RP_DOWN:
					if ((!g_bPaused) && (g_kRightPlayer.m_kPad.m_iYvel > 0))
						g_kRightPlayer.m_kPad.m_iYvel = 0;
					break;
			}
			break;
		}
	}
	}
}

// Present the points as bolls
void ShowPlayerPoints()
{
	unsigned int ui;
	SDL_Rect kPos;
	// Update only "playground" area
	kPos.x = PG_X1;
	kPos.y = PG_Y1;
	kPos.h = PG_HEIGHT;
	kPos.w = PG_WIDTH;
	SDL_BlitSurface(g_pBackground, &kPos, g_pScreen, &kPos);
	SDL_UpdateRects(g_pScreen, 1, &kPos);
	ShowObject(g_pScreen, &g_kLeftPlayer.m_kPad, true);
	ShowObject(g_pScreen, &g_kRightPlayer.m_kPad, true);
	// Paint bolls as points
	kPos.y = 50;
	kPos.x = 20;

	for (ui = 1; ui <= POINTS_TO_WIN; ui++)
	{
		if (ui <= g_kLeftPlayer.m_uiPoints)
			g_kBoll.m_pkImage = g_pBoll;
		else
			g_kBoll.m_pkImage = g_pBollScore;
		SDL_BlitSurface(g_kBoll.m_pkImage, NULL, g_pScreen, &kPos);
		SDL_UpdateRects(g_pScreen, 1, &kPos );
		kPos.x += kPos.w;
	}
	
	kPos.x = GRAPH_VRES / 2 + 20;
	for (ui = 1; ui <= POINTS_TO_WIN; ui++)
	{
		if (ui <= g_kRightPlayer.m_uiPoints)
			g_kBoll.m_pkImage = g_pBoll;
		else
			g_kBoll.m_pkImage = g_pBollScore;
		SDL_BlitSurface(g_kBoll.m_pkImage, NULL, g_pScreen, &kPos);
		SDL_UpdateRects(g_pScreen, 1, &kPos );
	kPos.x += kPos.w;
	}
	// Change to proper boll image !!!
	g_kBoll.m_pkImage = g_pBoll;
}

// Do what we should in a frameloop
bool FrameLoop()
{		
	bool bNewRound = false;
	MoveAllObjects();
	bNewRound = DetectCollisions();
	ShowObject(g_pScreen, &g_kBoll, false);
	ShowObject(g_pScreen, &g_kLeftPlayer.m_kPad, false);
	ShowObject(g_pScreen, &g_kRightPlayer.m_kPad, false);
	return bNewRound;
}

void NewRound()
{
	ShowPlayerPoints();
	// Place boll in the center of the playground
	g_kBoll.m_kPos.x = (PG_WIDTH / 2 + PG_X1) - (g_kBoll.m_kPos.w / 2);
	g_kBoll.m_kPos.y = (PG_HEIGHT / 2 + PG_Y1) - (g_kBoll.m_kPos.h / 2);
	// Randomize boll direction & speed
	if (rand() % 2)
		g_kBoll.m_iXvel = BOLL_MIN_XVEL;
	else
		g_kBoll.m_iXvel = -BOLL_MIN_XVEL;
	if (rand() % 2)
		g_kBoll.m_iYvel = (rand() % 3);
	else
		g_kBoll.m_iYvel = -(rand() % 3);
}

void NewGame()
{
	PlayAudioStream(AUDIO_LAUNCH);
	// Stop & place pads in the middle of the playground
	g_kLeftPlayer.m_kPad.m_kPos.y = (PG_HEIGHT / 2 + PG_Y1) - (g_kLeftPlayer.m_kPad.m_kPos.h / 2);
	g_kLeftPlayer.m_kPad.m_iXvel = 0;
	g_kLeftPlayer.m_kPad.m_iYvel = 0;
	g_kLeftPlayer.m_uiPoints = 0;
	g_kRightPlayer.m_kPad.m_kPos.y = g_kLeftPlayer.m_kPad.m_kPos.y;
	g_kRightPlayer.m_kPad.m_iXvel = 0;
	g_kRightPlayer.m_kPad.m_iYvel = 0;
	g_kRightPlayer.m_uiPoints = 0;
	NewRound();
	ShowObject(g_pScreen, &g_kBackground, true);
	ShowPlayerPoints();
	ShowObject(g_pScreen, &g_kBoll, true);
	ShowObject(g_pScreen, &g_kLeftPlayer.m_kPad, true);
	ShowObject(g_pScreen, &g_kRightPlayer.m_kPad, true);
}


// Initialize all game data
bool InitGameData()
{
	SDL_WM_SetCaption("Millennium Pong v0.61 RC1",NULL);
	// Initialize random generator
	srand( (unsigned)time( NULL ) );
	// Init audio hardware playback
	InitAudio();
	// Load & initialize all game data
	bool bOk = ( LoadImages() && LoadSounds() );
	if (bOk) InitGameObjects();
	return bOk;
}

// Free all game data
void FreeGameData()
{
	FreeImages();
	FreeSounds();
	CloseAudio();
}

//////////////////////////////////////////////////////////////////////////////////////
// Game main function
//////////////////////////////////////////////////////////////////////////////////////

int main(int argc, char* argv[])
{
	int iError = 0;
	unsigned int iTime = 0, iMs = 0, iSecSpeedUp = 0, iSecWait = 0;
	// Initialize SDL library
	iError = (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_NOPARACHUTE));
	if(!iError) 
	{
		// Initialize SDL Video mode
		g_pScreen = SDL_SetVideoMode(GRAPH_VRES, GRAPH_HRES, GRAPH_CDEPTH, SDL_SWSURFACE|SDL_ANYFORMAT);
		SDL_ShowCursor(SDL_DISABLE);
		if (g_pScreen != NULL)
		{
			if (!InitGameData()) iError = 1;

			while ((!g_bQuit) && (iError == 0))
			{
				// Play music
				if ( AudioSlotEmpty(0) )
					PlayAudioStream(AUDIO_MUSIC, true, 0); 
				// Check players points
				if ((g_kLeftPlayer.m_uiPoints == POINTS_TO_WIN) || (g_kRightPlayer.m_uiPoints == POINTS_TO_WIN))
					g_bNewGame = true;
				// Check for new game
				if (g_bNewGame) 
				{
					NewGame();
					g_bNewGame = false;
					iSecWait = iTime + 2000; //delay 2 sec
				}
				// Check for new round
				if (g_bNewRound)
				{
					NewRound();
					g_bNewRound = false;
					iSecWait = iTime + 1000; //delay 1 sec
				}
				// Read all events & keystrokes
				DetectEvents();
				// Get time in passed msec
				iTime = SDL_GetTicks();
				// Loop the game
				if ( (iSecWait == 0) && (!g_bPaused) )
				{
					// If iWait ms has elapsed -> do all stuff
					if ( iMs + TIME_WAIT <= iTime  )
					{
						g_bNewRound = FrameLoop();
						iMs = iTime + TIME_WAIT;
					}
					// If iSec has elapsed then speedup the boll next time it hits the wall
					if ( iSecSpeedUp + SEC_TO_SPEEDUP <= iTime )
					{
						g_bBollSpeedUp = true;
						iSecSpeedUp = iTime + SEC_TO_SPEEDUP;
					}
				}
				// Check seconds to wait
				if ( iSecWait > 0 )
				{
          //DetectEvents();
          //MoveAllObjects();
          //ShowObject(g_pScreen, &g_kLeftPlayer.m_kPad, false);
	        //ShowObject(g_pScreen, &g_kRightPlayer.m_kPad, false);

					if (iSecWait <= iTime)
						iSecWait = 0;
				}

			}
			FreeGameData();
		}
		SDL_Quit();
	}
	return iError;
}
