#include <idiom/io.h>
#include <idiom/memory.h>

//============================================================================//
// Generic Writer interface                                                   //
//============================================================================//

//============================================================================//
// Private helpers definition                                                 //
//============================================================================//

// Calls the drain function pointer and handles the errors gracefully
static ErrorCode WriterDrain(Writer *w, const uint8_t *data, size_t size);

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
  return WriterDrain(w, (const uint8_t *)data, size);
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
  return WriterDrain(w, NULL, 0);
}

//============================================================================//
// Private helpers implementation                                             //
//============================================================================//

static ErrorCode WriterDrain(Writer *w, const uint8_t *data, size_t size)
{
  ErrorCode err = w->drain(w, data, size);
  ASSERT(w->count <= w->capacity);

  // The WouldBlock error is temporary, we do not set it as sticky error simply
  // because we want the user to be able to try again later
  // TODO(andrea) check if this breaks something
  if (err != kErrWouldBlock) { w->error = err; }
  return err;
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
    if (err != kErrNone && r->end - r->start < size) { return err; }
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
