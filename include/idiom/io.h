#ifndef IDIOM_IO_H
#define IDIOM_IO_H

#include <idiom/basic.h>

//============================================================================//
// Generic Writer interface                                                   //
//============================================================================//

// The writer interface is basically a generalized object that is able to write
// data to the external world.
// The idea is that all the text IO, wire buffers and other similar things must
// go through a Writer. this because i want to write code that works on multiple
// platforms and i want to be able to abstract all the OS/hardware quirks in a
// way that allows me to have the application level code remain the same
typedef struct Writer {
  ErrorCode (*drain)(struct Writer *self, const uint8_t *data, size_t size);
  uint8_t   *buffer;
  size_t     count;
  size_t     capacity;
  ErrorCode  error;
} Writer;

// Writes a buffer into the writer, this may trigger the drain call if the data
// would overflow the buffer used by the writer.
ErrorCode WriterWrite(Writer *w, const void *data, size_t size);

// Writes a single byte into the writer, may trigger the drain call
ErrorCode WriterWriteByte(Writer *w, char c);

// Writes a string view into the writer, may trigger the drain call
ErrorCode WriterWriteStr(Writer *w, Str s);

// Flushes the data stored in the writer buffer, use this before you are done
// using the writer as there might be data that is still in the buffer
ErrorCode WriterFlush(Writer *w);

//============================================================================//
// Generic Reader interface                                                   //
//============================================================================//

// Just like the writer, the reader is a generic object that interfaces with the
// outer world in order to fetch data from it.
// This can be used for text IO, wire buffers and any other thing that can push
// data into our application level code
typedef struct Reader {
  ErrorCode (*fill)(struct Reader *self);
  uint8_t   *buffer;
  size_t     capacity;
  size_t     start;
  size_t     end;
  ErrorCode  error;
} Reader;

ErrorCode ReaderPeek(Reader *r, size_t size, Str *out);
ErrorCode ReaderTake(Reader *r, size_t size, Str *out);

#endif // IDIOM_IO_H
