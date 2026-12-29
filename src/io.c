#include <idiom/io.h>
#include <idiom/memory.h>

//============================================================================//
// Generic Writer interface                                                   //
//============================================================================//

//============================================================================//
// Public interface implementation                                            // 
//============================================================================//

ErrorCode WriterWrite(Writer *w, const void *data, size_t size)
{
  if (w == NULL || (data == NULL && size != 0)) { return kErrInvalidParam; }
  if (w->error != kErrNone) { return w->error; }
  if (size == 0) { return kErrNone; }
  if (size <= w->capacity - w->count) {
    MemoryCopy(w->buffer + w->count, data, size);
    w->count += size;
    return kErrNone;
  }
  w->error = w->drain(w, (const uint8_t *)data, size);
  return w->error;
}

ErrorCode WriterWriteByte(Writer *w, char c)
{
  return WriterWrite(w, &c, 1);
}

ErrorCode WriterWriteStr(Writer *w, Str s)
{
  return WriterWrite(w, s.data, s.size);
}

ErrorCode WriterFlush(Writer *w)
{
  if (w == NULL) { return kErrInvalidParam; }
  if (w->error != kErrNone) { return w->error; }
  w->error = w->drain(w, NULL, 0);
  return w->error;
}

//============================================================================//
// Generic Reader interface                                                   //
//============================================================================//

//============================================================================//
// Private helpers definition                                                 // 
//============================================================================//

static ErrorCode ReaderMore(Reader *r);

//============================================================================//
// Public interface implementation                                            // 
//============================================================================//

ErrorCode ReaderPeek(Reader *r, size_t size, Str *out)
{
  if (r == NULL || out == NULL) { return kErrInvalidParam; }
  if (size > r->capacity) { return kErrInvalidParam; }
  while (r->end - r->start < size) {
    ErrorCode err = ReaderMore(r);
    if (err != kErrNone) { return err; }
  }
  out->data = (const char *)r->buffer + r->start;
  out->size = size;
  return kErrNone;
}

ErrorCode ReaderTake(Reader *r, size_t size, Str *out)
{
  if (r == NULL || out == NULL) { return kErrInvalidParam; }
  ErrorCode err = ReaderPeek(r, size, out);
  if (err == kErrNone) { r->start += size; }
  return err;
}

//============================================================================//
// Private helpers implementation                                             // 
//============================================================================//

static ErrorCode ReaderMore(Reader *r)
{
  ErrorCode err;
  size_t old_end;
  if (r == NULL) { return kErrInvalidParam; }
  if (r->error != kErrNone) { return r->error; }
  if (r->end == r->capacity) {
    if (r->start == 0) { return kErrOverflow; }
    MemoryMove(r->buffer, r->buffer + r->start, r->end - r->start);
    r->end -= r->start;
    r->start = 0;
  }
  old_end = r->end;
  err = r->fill(r);
  ASSERT(r->end >= old_end && r->end <= r->capacity);
  if (err == kErrNone && r->end == old_end) { err = kErrWouldBlock; }
  if (err != kErrWouldBlock) { r->error = err; }
  return err;
}
