#ifndef ColorBufferToRDRAM_H
#define ColorBufferToRDRAM_H

#include <memory>
#include <array>
#include <vector>
#include <Graphics/ObjectHandle.h>
#include <GraphicsDrawer.h>

namespace graphics {
	class ColorBufferReader;
}

struct CachedTexture;
struct FrameBuffer;

struct fbcopy;

class ColorBufferToRDRAM
{
public:
	void init();
	void destroy();

	// _finished: the game is done with the picture, so it may be put there when it is first looked at
	void copyToRDRAM(u32 _address, bool _sync, bool _finished = false);
	void copyChunkToRDRAM(u32 _startAddress);
	// An auxiliary picture, all at once with the others (fbcopy_small_end) when there is a small way
	void copyAuxToRDRAM(u32 _address);

	static ColorBufferToRDRAM & get();

private:
	ColorBufferToRDRAM();
	ColorBufferToRDRAM(const ColorBufferToRDRAM &) = delete;
	virtual ~ColorBufferToRDRAM();

	union RGBA {
		struct {
			u8 r, g, b, a;
		};
		u32 raw;
	};

	// _onDemand: may be left to _copyOnDemand(), and whether it was
	bool _prepareCopy(u32& _startAddress, bool * _onDemand = nullptr);

	void _copy(u32 _startAddress, u32 _endAddress, bool _sync);

	// The whole picture, put into RDRAM only when something looks at it there (glsm/fbcopy.h).
	bool _copyOnDemand(const GraphicsDrawer::BlitOrCopyRectParams & _params);
	bool _copySmall(u32 _address);
	static void _putRows(const fbcopy * _job, const u8 * _pixels, u32 _y0, u32 _y1, u8 * _dst);
	static void _onDone(const fbcopy * _job);

	// Convert pixel from video memory to N64 buffer format.
	static u8 _RGBAtoR8(u8 _c, u32 x, u32 y);
	static u16 _RGBAtoRGBA16(u32 _c, u32 x, u32 y);
	static u32 _RGBAtoRGBA32(u32 _c, u32 x, u32 y);

	FrameBuffer * m_pCurFrameBuffer;

	static u32 m_blueNoiseIdx;
};

void copyWhiteToRDRAM(FrameBuffer * _pBuffer);

#endif // ColorBufferToRDRAM
