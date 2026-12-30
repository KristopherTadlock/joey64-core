#ifndef RDRAMtoColorBuffer_H
#define RDRAMtoColorBuffer_H

#include <vector>
#include <memory>
#include <Graphics/ObjectHandle.h>
#include <FrameBuffer.h>

struct CachedTexture;
struct FrameBuffer;

class RDRAMtoColorBuffer
{
public:
	void init();
	void destroy();

	void addAddress(u32 _address, u32 _size);

	void copyFromRDRAM(u32 _address, bool _bCFB);
	void copyFromRDRAM(FrameBuffer * _pBuffer);

	static RDRAMtoColorBuffer & get();

private:
	RDRAMtoColorBuffer();
	RDRAMtoColorBuffer(const RDRAMtoColorBuffer &) = delete;

	void _copyFromRDRAM(u32 _height, bool _fullAlpha);
	void _setTexture(u32 _width, u32 _height);
	void reset();

	class Cleaner
	{
	public:
		Cleaner(RDRAMtoColorBuffer * _p) : m_p(_p), m_pCurrentBuffer(frameBufferList().getCurrent()) {}
		~Cleaner()
		{
			m_p->reset();
			frameBufferList().setCurrent(m_pCurrentBuffer);
		}
	private:
		RDRAMtoColorBuffer * m_p;
		FrameBuffer * m_pCurrentBuffer;
	};

	FrameBuffer * m_pCurBuffer;
	CachedTexture * m_pTexture;
	// One texture for each of the last few picture sizes. A driver may copy a whole texture, out of memory that is
	// slow to read, when a part of one that is still being drawn from is written; not when all of it is.
	static const u32 numTextures = 4;
	CachedTexture * m_textures[numTextures] = {};
	u32 m_nextTexture = 0;
	std::vector<u32> m_vecAddress;
	u8* m_pbuf;
};

#endif // RDRAMtoColorBuffer_H
