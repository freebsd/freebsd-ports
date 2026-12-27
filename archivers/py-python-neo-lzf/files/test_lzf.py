def test_lzf_roundtrip():
    import lzf
    data = b"hello world, this is a test string for lzf compression, padded to be long enough for compression to succeed"
    compressed = lzf.compress(data)
    assert compressed is not None
    decompressed = lzf.decompress(compressed, len(data))
    assert decompressed == data


def test_lzf_compress_with_maxlen():
    import lzf
    data = b"some data to compress with explicit max length"
    compressed = lzf.compress(data, len(data) * 2)
    assert compressed is not None
    decompressed = lzf.decompress(compressed, len(data) * 2)
    assert decompressed == data
