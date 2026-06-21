#ifndef TERRAIN_H
#define TERRAIN_H

#include "..\SDL\include\SDL.h"
#include "..\Astar\AstarGraph.h"

typedef struct terrainNode TterrainNode;

struct terrainNode
{
	AstarGraphNode
		*m_pkMapNode;
	SDL_Surface
		*m_pkSelfSurface,
		*m_pkVisibleSurface,
		*m_pkHiddenSurface;
	SDL_Rect 
		m_kTerrainPos;
	unsigned int
		m_uiMidX,
		m_uiMidY;
	bool
		m_bVisible;
};

typedef class terrain Tterrain;

class terrain : public AstarGraph
{
private:
	SDL_Surface
		*m_pkSelfSurface,

		*m_pkForestSurface,
		*m_pkWaterSurface,
		*m_pkGrasSurface,
		*m_pkSandSurface,
		*m_pkMyrSurface,
		*m_pkHomeSurface,
		*m_pkSpaceSurface;

	terrainNode
		*m_pkTerrainNodes;

	unsigned int
		m_uiNodeSize;

protected:

public:
	terrain();
	virtual ~terrain();

	SDL_Surface *surface();

	bool loadTextures();
	void init(const char *pcFileName, SDL_PixelFormat *format, unsigned int uiTextureSize);

	TterrainNode *atPosition(unsigned int uiX, unsigned int uiY);
	TterrainNode *atIndex(unsigned int uiX, unsigned int uiY);
	void updateVisibleTerrain(TterrainNode *pkTerrainNode, unsigned int iRange);

	unsigned int nodeSize() { return m_uiNodeSize; }

	TterrainNode *operator[] (unsigned int uiIndex);

};

#endif 
