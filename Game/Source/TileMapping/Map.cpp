#include "GamePCH.h"
#include "Map.h"


Map::Map(char* filename)
{
    long flength;
    char* content = fw::LoadCompleteFile(filename, &flength);

    cJSON* jRoot = cJSON_Parse(content);

    if (jRoot != nullptr)
    {
        m_MapSize.x = cJSON_GetObjectItem(jRoot, "Width")->valueint;
        m_MapSize.y = cJSON_GetObjectItem(jRoot, "Height")->valueint;

        m_TileSize.x = (float)cJSON_GetObjectItem(jRoot, "TileSizeW")->valuedouble;
        m_TileSize.y = (float)cJSON_GetObjectItem(jRoot, "TileSizeH")->valuedouble;

        cJSON* jLayout = cJSON_GetObjectItem(jRoot, "Layout");
        int index = cJSON_GetArraySize(jLayout);

        //m_Layout  = new Til

        for (int y = 0; y < m_MapSize.y; y++)
        {
            for (int x = 0; x < m_MapSize.x; x++)
            {
                // int INDEX = ((MAP_HEIGHT - 1 - y) * MAP_WIDTH + x); //I Feel like this is a little bit of a hack
                // //GLuint TEXTURE = LEVEL_1[INDEX] + 1;
                //
                // if (LEVEL_1[INDEX] == 9) //NOTICE:  Assuming I leave the player as 9
                // {
                //     LEVEL_1[INDEX] = 0;
                //     m_PlayerStart = fw::Vec2(x + 0.2f, y + 0.2f);
                // }
                //
                // Tile* tile = new Tile(m_TileData[LEVEL_1[INDEX]]);
                // tile->SetScale(TILE_SIZE, TILE_SIZE);
                // tile->SetPosition(TILE_SIZE * x, TILE_SIZE * y);
                // m_GameObjects.push_back(tile);
                // m_Tiles.push_back(tile);
            }
        }


        cJSON_free(jRoot);
        delete[] content;
    }
}

void Map::Draw(Camera* cam)
{

    for (int y = 0; y < m_MapSize.y; y++)
    {
        for (int x = 0; x < m_MapSize.x; x++)
        {
            int INDEX = ((MAP_HEIGHT - 1 - y) * MAP_WIDTH + x); //I Feel like this is a little bit of a hack

            //get index;
            //TileTypes = m_Layout[tileIndex]
            //TileProperties
            //

        }
    }
}

bool Map::IsTileWalkable(fw::Vec2 worldpos)
{
    int tx = worldpos.x / m_TileSize.x;
    int ty = worldpos.y / m_TileSize.y;

    int tileIndex = ty * m_MapSize.x + tx;

    /*
    TileTypes tileTypes  = m_Layout[tileIndex];
    
    return Properties[tileTypes].isWalkable
    
    bool Tilemap::IsTileWalkable(vec2 worldPos)
{
    int tx = worldPos.x / m_TileSize.x;
    int ty = worldPos.y / m_TileSize.y;

    int tileIndex = ty * m_MapSize.x + tx;

    TileTypes tileType = m_Layout[tileIndex];
    return m_Props[(int)tileType].m_IsWalkable;
}


    */

    return false;
}
