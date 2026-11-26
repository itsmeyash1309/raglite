#include "chunk.h"
#include <gtest/gtest.h>

#include <string>
#include <vector>

using namespace std;

// Test case 1: Empty text produces 0 chunks
TEST(ChunkTest, EmptyTextProducesZeroChunks) {
  string text = "";
  auto chunks = chunkByWords(text, 10, 2);
  EXPECT_TRUE(chunks.empty());

  string whitespace_only = "   \n\t  \n ";
  auto ws_chunks = chunkByWords(whitespace_only, 10, 2);
  EXPECT_TRUE(ws_chunks.empty());
}

// Test case 2: Text shorter than one chunk produces exactly 1 chunk
TEST(ChunkTest, TextShorterThanChunkSizeProducesOneChunk) {
  string text = "apple banana cherry";
  auto chunks = chunkByWords(text, 10, 2);

  ASSERT_EQ(chunks.size(), 1);
  EXPECT_EQ(chunks[0].id, 0);
  EXPECT_EQ(chunks[0].position, 0);
  EXPECT_EQ(chunks[0].text, "apple banana cherry");
}

// Test case 3: Overlap larger than or equal to chunk size is safely clamped
// without infinite loops
TEST(ChunkTest, OverlapLargerThanOrEqualChunkSizeSafelyHandled) {
  string text = "one two three four five six seven";
  // Overlap of 5 on chunk size of 3 -> clamped to 2 (step size 1)
  auto chunks = chunkByWords(text, 3, 5);

  EXPECT_FALSE(chunks.empty());
  // With step size 1, positions advance 0, 1, 2, ...
  EXPECT_EQ(chunks[0].text, "one two three");
  EXPECT_EQ(chunks[1].text, "two three four");
  EXPECT_EQ(chunks[chunks.size() - 1].position,
            static_cast<int>(chunks.size() - 1));
}

// Test case 4: Normal case with standard overlap
TEST(ChunkTest, NormalCaseWithOverlap) {
  string text = "word0 word1 word2 word3 word4 word5 word6 word7 word8 word9";
  // 10 words, chunk size 4, overlap 2 -> step size is 2
  // Chunk 0: word0 word1 word2 word3 (indices 0..3)
  // Chunk 1: word2 word3 word4 word5 (indices 2..5)
  // Chunk 2: word4 word5 word6 word7 (indices 4..7)
  // Chunk 3: word6 word7 word8 word9 (indices 6..9)
  auto chunks = chunkByWords(text, 4, 2, 42);

  ASSERT_EQ(chunks.size(), 4);

  EXPECT_EQ(chunks[0].id, 0);
  EXPECT_EQ(chunks[0].documentId, 42);
  EXPECT_EQ(chunks[0].position, 0);
  EXPECT_EQ(chunks[0].text, "word0 word1 word2 word3");

  EXPECT_EQ(chunks[1].id, 1);
  EXPECT_EQ(chunks[1].position, 1);
  EXPECT_EQ(chunks[1].text, "word2 word3 word4 word5");

  EXPECT_EQ(chunks[2].id, 2);
  EXPECT_EQ(chunks[2].position, 2);
  EXPECT_EQ(chunks[2].text, "word4 word5 word6 word7");

  EXPECT_EQ(chunks[3].id, 3);
  EXPECT_EQ(chunks[3].position, 3);
  EXPECT_EQ(chunks[3].text, "word6 word7 word8 word9");
}
