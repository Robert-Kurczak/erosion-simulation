#include "TerrainRenderer.hpp"

#include <cassert>
#include <limits>
#include <raylib.h>
#include <raymath.h>

Image TerrainRenderer::convertToTextureImage(
    const TerrainData& terrainData
) {
    assert(
        terrainData.getResolutionX() <= std::numeric_limits<int>::max()
    );
    assert(
        terrainData.getResolutionZ() <= std::numeric_limits<int>::max()
    );

    Image textureImage {
        .data = MemAlloc(
            terrainData.getResolutionX() * terrainData.getResolutionZ() *
            4
        ),
        .width = static_cast<int>(terrainData.getResolutionX()),
        .height = static_cast<int>(terrainData.getResolutionZ()),
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8,
    };

    uint8_t* textureImageData = static_cast<uint8_t*>(textureImage.data);

    // TODO use std::memcpy?
    for (uint32_t y = 0; y < terrainData.getResolutionZ(); y++) {
        for (uint32_t x = 0; x < terrainData.getResolutionX(); x++) {
            const uint32_t pixelIndex =
                y * terrainData.getResolutionX() + x;
            const Color pixelValue = terrainData.colorAt(pixelIndex);

            textureImageData[pixelIndex * 4 + 0] = pixelValue.r;
            textureImageData[pixelIndex * 4 + 1] = pixelValue.g;
            textureImageData[pixelIndex * 4 + 2] = pixelValue.b;
            textureImageData[pixelIndex * 4 + 3] = pixelValue.a;
        }
    }

    return textureImage;
}

void TerrainRenderer::cleanup() {
    UnloadModel(terrainModel_);

    if (terrainTexture_.id != 0) {
        UnloadTexture(terrainTexture_);
    }
}

TerrainRenderer::TerrainRenderer(IMeshGenerator& meshGenerator) :
    meshGenerator_(meshGenerator) {}

void TerrainRenderer::setupModel(
    const TerrainData& terrainData,
    const Vector3& lightSource
) {
    cleanup();

    const Image textureImage = convertToTextureImage(terrainData);

    terrainMesh_ =
        meshGenerator_.generateIlluminatedMesh(terrainData, lightSource);

    UploadMesh(&terrainMesh_, true);

    terrainModel_ = LoadModelFromMesh(terrainMesh_);
    terrainTexture_ = LoadTextureFromImage(textureImage);
    terrainModel_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture =
        terrainTexture_;

    UnloadImage(textureImage);
}

void TerrainRenderer::renderModel(
    const TerrainData& terrainData,
    const Vector3& lightSource
) {
    meshGenerator_.updateIlluminatedMesh(
        terrainMesh_, terrainData, lightSource
    );

    UpdateMeshBuffer(
        terrainMesh_,
        0,
        terrainMesh_.vertices,
        terrainMesh_.vertexCount * 3 * sizeof(float),
        0
    );

    UpdateMeshBuffer(
        terrainMesh_,
        3,
        terrainMesh_.colors,
        terrainMesh_.vertexCount * 4 * sizeof(uint8_t),
        0
    );

    UpdateTexture(terrainTexture_, terrainData.getColorMap().data());
    DrawModel(terrainModel_, terrainData.getWorldPosition(), 1.0f, WHITE);
}