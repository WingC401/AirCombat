// ============================================================
// WeaponUI.cpp
// WEAPON_UI クラスの実装
// ミサイルとフレアの残りを、画面の右下にアイコンで表示する。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "WeaponUI.h"

#include "Framework\Graphics\Texture.h"
#include "Game\System\WarningManager.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\Player\Player.h"
#include "Game\Weapon\WeaponSystem.h"

#include <string.h>

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void WEAPON_UI::Initialize()
{
	// ─── 頂点バッファ生成
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DYNAMIC;
	lBd.ByteWidth = sizeof(VERTEX_3D) * VERTEX_MAX;
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	RENDERER::GetDevice()->CreateBuffer(&lBd, NULL, &m_pVertexBuffer);

	// ─── テクスチャ読み込み
	m_pMissileTexture = TEXTURE::Load("Asset\\Texture\\missileIcon.png");
	m_pFlareTexture = TEXTURE::Load("Asset\\Texture\\flareIcon.png");

	CreateShader();

	m_vertices.reserve(VERTEX_MAX);

	// ─── プレイヤーと、その武器
	m_pPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pScene);
	if (m_pPlayer != nullptr)
	{
		m_pWeaponSystem = m_pPlayer->GetWeaponSystem();
	}
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void WEAPON_UI::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	ReleaseShader();
}

// ------------------------------------------------------------
// GetRowWidth
// アイコンの並び全体の横幅と、左端・上端の位置
// 引数：なし
// ------------------------------------------------------------
float WEAPON_UI::GetRowWidth()
{
	const float lMissileWidth = WEAPON_ICON_HEIGHT * WEAPON_MISSILE_ASPECT;
	const float lFlareWidth = WEAPON_ICON_HEIGHT * WEAPON_FLARE_ASPECT;

	// ─── アイコンの幅の合計 + 同じ種類同士の間隔 + ミサイルとフレアの間の間隔
	const int lSpaceCount = (PLAYER::PLAYER_MISSILE_SLOT - 1) + (PLAYER::PLAYER_FLARE_SLOT - 1);

	return lMissileWidth * PLAYER::PLAYER_MISSILE_SLOT + lFlareWidth * PLAYER::PLAYER_FLARE_SLOT
		+ WEAPON_ICON_SPACE * lSpaceCount + WEAPON_GROUP_SPACE;
}

// ------------------------------------------------------------
// GetRowLeft
// アイコンの並びの、左端の位置を返す
// 引数：なし
// ------------------------------------------------------------
float WEAPON_UI::GetRowLeft()
{
	return SCREEN_WIDTH - WEAPON_MARGIN_RIGHT - GetRowWidth();
}

// ------------------------------------------------------------
// GetRowTop
// アイコンの並びの、上端の位置を返す
// 引数：なし
// ------------------------------------------------------------
float WEAPON_UI::GetRowTop()
{
	return SCREEN_HEIGHT - WEAPON_MARGIN_BOTTOM - WEAPON_ICON_HEIGHT;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void WEAPON_UI::Update()
{
	// ─── 色
	m_iconColor = XMFLOAT3(1.0f, 1.0f, 1.0f);
	m_iconColor = WARNING_MANAGER::ApplyColor(m_pScene, m_iconColor);
}

// ------------------------------------------------------------
// AddQuad
// 四角形 1 枚を追加する
// 引数：x - X 位置
//        y - Y 位置
//        width - 幅
//        height - 高さ
//        v0 - 画像の縦の範囲の始まり
//        v1 - 画像の縦の範囲の終わり
//        alpha - 濃さ
// ------------------------------------------------------------
void WEAPON_UI::AddQuad(float x, float y, float width, float height, float v0, float v1, float alpha)
{
	// ─── 入りきらないぶん・高さのないものは描かない
	if (static_cast<int>(m_vertices.size()) + 6 > VERTEX_MAX) return;
	if (height <= 0.0f) return;

	// ─── 左上、右上、左下 / 右上、右下、左下 の順
	const XMFLOAT3 lPosition[6] =
	{
		XMFLOAT3(x, y, 0.0f),
		XMFLOAT3(x + width, y, 0.0f),
		XMFLOAT3(x, y + height, 0.0f),
		XMFLOAT3(x + width, y, 0.0f),
		XMFLOAT3(x + width, y + height, 0.0f),
		XMFLOAT3(x, y + height, 0.0f),
	};
	const XMFLOAT2 lTexCoord[6] =
	{
		XMFLOAT2(0.0f, v0),
		XMFLOAT2(1.0f, v0),
		XMFLOAT2(0.0f, v1),
		XMFLOAT2(1.0f, v0),
		XMFLOAT2(1.0f, v1),
		XMFLOAT2(0.0f, v1),
	};

	VERTEX_3D lVertex{};
	lVertex.normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex.diffuse = XMFLOAT4(m_iconColor.x, m_iconColor.y, m_iconColor.z, alpha);

	for (int lI = 0; lI < 6; lI++)
	{
		lVertex.position = lPosition[lI];
		lVertex.texCoord = lTexCoord[lI];
		m_vertices.push_back(lVertex);
	}
}

// ------------------------------------------------------------
// AddIcon
// アイコン 1 個を追加する
// 引数：x - X 位置
//        y - Y 位置
//        width - 幅
//        height - 高さ
//        rate - 割合
// ------------------------------------------------------------
void WEAPON_UI::AddIcon(float x, float y, float width, float height, float rate)
{
	// ─── アイコンを上下 2 つに分けて描く。
	// 下から rate の割合までが「補充の済んだ部分」、その上が「まだの部分」
	const float lEmptyRate = 1.0f - ClampFloat(rate, 0.0f, 1.0f);
	const float lEmptyHeight = height * lEmptyRate;

	AddQuad(x, y, width, lEmptyHeight, 0.0f, lEmptyRate, WEAPON_EMPTY_ALPHA);
	AddQuad(x, y + lEmptyHeight, width, height - lEmptyHeight, lEmptyRate, 1.0f, WEAPON_ALPHA);
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void WEAPON_UI::Draw()
{
	if (m_pVertexBuffer == nullptr) return;

	if (m_pPlayer == nullptr || m_pWeaponSystem == nullptr) return;

	// ─── 撃墜されているあいだは出さない
	if (m_pPlayer->IsDead()) return;

	m_vertices.clear();

	const float lMissileWidth = WEAPON_ICON_HEIGHT * WEAPON_MISSILE_ASPECT;
	const float lFlareWidth = WEAPON_ICON_HEIGHT * WEAPON_FLARE_ASPECT;
	const float lTop = SCREEN_HEIGHT - WEAPON_MARGIN_BOTTOM - WEAPON_ICON_HEIGHT;

	// ─── 右端から左へ並べていく: フレア、間隔を空けてミサイル
	float lX = SCREEN_WIDTH - WEAPON_MARGIN_RIGHT;

	// ─── フレア
	const int lFlareStart = static_cast<int>(m_vertices.size());
for (int lI = m_pWeaponSystem->GetFlareSlot() - 1; lI >= 0; lI--)
	{
		lX -= lFlareWidth;
		AddIcon(lX, lTop, lFlareWidth, WEAPON_ICON_HEIGHT,m_pWeaponSystem->GetFlareReloadRate(lI));
		lX -= WEAPON_ICON_SPACE;
	}
	const int lFlareCount = static_cast<int>(m_vertices.size()) - lFlareStart;

	lX -= (WEAPON_GROUP_SPACE - WEAPON_ICON_SPACE);

	// ─── ミサイル
	const int lMissileStart = static_cast<int>(m_vertices.size());
for (int lI = m_pWeaponSystem->GetMissileSlot() - 1; lI >= 0; lI--)
	{
		lX -= lMissileWidth;
		AddIcon(lX, lTop, lMissileWidth, WEAPON_ICON_HEIGHT,m_pWeaponSystem->GetMissileReloadRate(lI));
		lX -= WEAPON_ICON_SPACE;
	}
	const int lMissileCount = static_cast<int>(m_vertices.size()) - lMissileStart;

	const int lVertexCount = static_cast<int>(m_vertices.size());
	if (lVertexCount == 0) return;

	// ─── 頂点バッファへ書き込む
	D3D11_MAPPED_SUBRESOURCE lMsr{};
	HRESULT lHr = RENDERER::GetDeviceContext()->Map(m_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &lMsr);
	if (FAILED(lHr) || lMsr.pData == nullptr) return;

	memcpy(lMsr.pData, m_vertices.data(), sizeof(VERTEX_3D) * lVertexCount);

	RENDERER::GetDeviceContext()->Unmap(m_pVertexBuffer, 0);

	// ─── シェーダーと、2D の投影の設定
	BeginDraw();

	// ─── マトリクス設定
	RENDERER::SetWorldMatrix(XMMatrixIdentity());

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	lMaterial.diffuse = { 1.0f, 1.0f, 1.0f, 1.0f };
	lMaterial.textureEnable = true;
	RENDERER::SetMaterial(lMaterial);

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// ─── 加算合成で描く
	RENDERER::SetAddBlendEnable(true);

	// ─── フレア
	if (lFlareCount > 0)
	{
		RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_pFlareTexture);
		RENDERER::GetDeviceContext()->Draw(lFlareCount, lFlareStart);
	}

	// ─── ミサイル
	if (lMissileCount > 0)
	{
		RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_pMissileTexture);
		RENDERER::GetDeviceContext()->Draw(lMissileCount, lMissileStart);
	}

	RENDERER::SetAddBlendEnable(false);
}
