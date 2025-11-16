#include "terrain.h"

#include <fstream>
#include <string>

using namespace std;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

terrain::terrain()
{
	m_pkSelfSurface = NULL;

	m_pkForestSurface = NULL;
	m_pkWaterSurface = NULL;
	m_pkGrasSurface = NULL;
	m_pkSandSurface = NULL;
	m_pkMyrSurface = NULL;
	m_pkHomeSurface = NULL;
	m_pkSpaceSurface = NULL;

	m_pkTerrainNodes = NULL;
}

terrain::~terrain()
{
	SDL_FreeSurface(m_pkSelfSurface);

	SDL_FreeSurface(m_pkForestSurface);
	SDL_FreeSurface(m_pkWaterSurface);
	SDL_FreeSurface(m_pkGrasSurface);
	SDL_FreeSurface(m_pkSandSurface);
	SDL_FreeSurface(m_pkMyrSurface);
	SDL_FreeSurface(m_pkHomeSurface);
	SDL_FreeSurface(m_pkSpaceSurface);

	delete [] m_pkTerrainNodes;
}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

SDL_Surface *terrain::surface()
{
	return m_pkSelfSurface;
}

bool terrain::loadTextures()
{
	m_pkForestSurface = SDL_LoadBMP(".\\images\\forest.bmp");
	m_pkWaterSurface = SDL_LoadBMP(".\\images\\water.bmp");
	m_pkGrasSurface = SDL_LoadBMP(".\\images\\gras.bmp");
	m_pkSandSurface = SDL_LoadBMP(".\\images\\sand.bmp");
	m_pkMyrSurface = SDL_LoadBMP(".\\images\\myr.bmp");
	m_pkHomeSurface = SDL_LoadBMP(".\\images\\home.bmp");
	m_pkSpaceSurface = SDL_LoadBMP(".\\images\\space.bmp");
	return true;
}

void terrain::init(const char *pcFileName, SDL_PixelFormat *format, unsigned int uiTextureSize)
{
	m_uiNodeSize = uiTextureSize;

	fstream kTerrainFile;
	string kLine;
	kTerrainFile.open(pcFileName, ios::in);
	if (kTerrainFile.is_open())
	{
		getline(kTerrainFile,kLine);
		kTerrainFile.seekg(0, ios_base::beg);
		kTerrainFile.clear();

		create(kLine.length(), kLine.length());
		m_pkTerrainNodes = new terrainNode[size()];

		m_pkSelfSurface = SDL_CreateRGBSurface( 
			SDL_HWSURFACE|SDL_ANYFORMAT, 
			Xsize() * m_uiNodeSize,
			Ysize() * m_uiNodeSize,
			format->BitsPerPixel,
			0,0,0,
			0 );

		unsigned int uiH, uiV;

		for (uiV=0; uiV<Ysize(); uiV++)
		{
			getline(kTerrainFile,kLine);
			for (uiH=0; uiH<Ysize(); uiH++)
			{
				unsigned int uiInd = index(uiH, uiV);

				// link !!!
				m_pkTerrainNodes[uiInd].m_pkMapNode = &m_kMap[uiInd];

				m_pkTerrainNodes[uiInd].m_pkVisibleSurface = m_pkForestSurface;
				m_pkTerrainNodes[uiInd].m_kTerrainPos.h = m_uiNodeSize;
				m_pkTerrainNodes[uiInd].m_kTerrainPos.w = m_uiNodeSize;
				m_pkTerrainNodes[uiInd].m_kTerrainPos.x = uiH * m_uiNodeSize;
				m_pkTerrainNodes[uiInd].m_kTerrainPos.y = uiV * m_uiNodeSize;

				// default - make hidden forest
				m_pkTerrainNodes[uiInd].m_pkHiddenSurface = m_pkSpaceSurface;
				m_pkTerrainNodes[uiInd].m_pkSelfSurface = m_pkTerrainNodes[uiInd].m_pkHiddenSurface;
				m_pkTerrainNodes[uiInd].m_bVisible = false;
				m_pkTerrainNodes[uiInd].m_pkMapNode->m_bEnabled = false;
				//m_pkTerrainNodes[uiInd].m_pkMapNode->m_fCost = -1.0;
				m_pkTerrainNodes[uiInd].m_pkVisibleSurface = m_pkForestSurface;

				m_pkTerrainNodes[uiInd].m_uiMidX = 
					m_pkTerrainNodes[uiInd].m_kTerrainPos.x + m_pkTerrainNodes[uiInd].m_kTerrainPos.w / 2;
				m_pkTerrainNodes[uiInd].m_uiMidY = 
					m_pkTerrainNodes[uiInd].m_kTerrainPos.y + m_pkTerrainNodes[uiInd].m_kTerrainPos.h / 2;

			
				if (kLine[uiH] == '.')
				{
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_fCost = 1.0;
					m_pkTerrainNodes[uiInd].m_pkVisibleSurface = m_pkGrasSurface;
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_bEnabled = true;
				}
				// "myr" "'"
				else if (kLine[uiH] == 39)
				{
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_fCost = 1.0 / (1.0/2.0);
					m_pkTerrainNodes[uiInd].m_pkVisibleSurface = m_pkMyrSurface;
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_bEnabled = true;
				}
				// water
				else if (kLine[uiH] == '~')
				{
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_fCost = 1.0 / (1.0/4.0);
					m_pkTerrainNodes[uiInd].m_pkVisibleSurface = m_pkWaterSurface;
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_bEnabled = true;
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_uiID = 1;
				}
				// sand
				else if (kLine[uiH] == ':')
				{
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_fCost = 1.0 / (2.0/3.0);
					m_pkTerrainNodes[uiInd].m_pkVisibleSurface = m_pkSandSurface;
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_bEnabled = true;
				}
				// home
				else if (kLine[uiH] == 'H')
				{
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_fCost = 1.0;
					m_pkTerrainNodes[uiInd].m_pkVisibleSurface = m_pkHomeSurface;
					m_pkTerrainNodes[uiInd].m_pkMapNode->m_bEnabled = true;
				}

				m_pkTerrainNodes[uiInd].m_pkSelfSurface = m_pkTerrainNodes[uiInd].m_pkVisibleSurface;
				m_pkTerrainNodes[uiInd].m_bVisible = true;

			}
		}
		kTerrainFile.close();
	}

	linkNeighboors();

	//
	for (unsigned int ui = 0; ui<size(); ui++)
		SDL_BlitSurface(m_pkTerrainNodes[ui].m_pkSelfSurface, NULL, m_pkSelfSurface, &m_pkTerrainNodes[ui].m_kTerrainPos);

}

TterrainNode *terrain::atPosition(unsigned int uiX, unsigned int uiY)
{
	unsigned int uiIndex = index(uiX / m_uiNodeSize, uiY / m_uiNodeSize);
	if (uiIndex < size())
		return &m_pkTerrainNodes[uiIndex];
	else
		return NULL;
}

TterrainNode *terrain::atIndex(unsigned int uiX, unsigned int uiY)
{
	unsigned int uiIndex = index(uiX, uiY);
	if (uiIndex < size())
		return &m_pkTerrainNodes[uiIndex];
	else
		return NULL;
}

void terrain::updateVisibleTerrain(TterrainNode *pkTerrainNode, unsigned int iRange)
{
	if (pkTerrainNode != NULL)
	{
		if (!pkTerrainNode->m_bVisible)
		{
			pkTerrainNode->m_bVisible = true;
			pkTerrainNode->m_pkSelfSurface = pkTerrainNode->m_pkVisibleSurface;
			//unsigned int uiIndex = pkTerrainNode->m_uiIndex;
			SDL_BlitSurface(pkTerrainNode->m_pkSelfSurface, NULL, m_pkSelfSurface, &pkTerrainNode->m_kTerrainPos);
		}
		if (iRange > 0)
		{
			for (unsigned int uiNeighboor = 0; uiNeighboor < 8; uiNeighboor++)
			{
				unsigned int 
					uiNeighboorIndex = getNeighboorIndex(pkTerrainNode->m_pkMapNode, uiNeighboor);
				
				if (uiNeighboorIndex < size())
					updateVisibleTerrain(&m_pkTerrainNodes[uiNeighboorIndex], iRange - 1);
			}
		}
	}
}

TterrainNode *terrain::operator[] (unsigned int uiIndex)
{
	if (uiIndex < size())
		return &m_pkTerrainNodes[uiIndex];
	else
		return NULL;
}