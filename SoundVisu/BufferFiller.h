#ifndef bufferfiller_h
#define bufferfiller_h

#include <vector>

// At each call of the fillIn function, multiple filled buffers are returned, 
// the leftovers are kept in memory.

template<int IN_BUFFER_LEN, int OUT_BUFFER_LEN>
class BufferFiller {
public:
  typedef std::array<float, IN_BUFFER_LEN> in_buffer_type;
  typedef std::array<float, OUT_BUFFER_LEN> out_buffer_type;
  typedef std::vector<out_buffer_type> out_buffer_list_type;

  BufferFiller(){};

  out_buffer_list_type fillIn(in_buffer_type buffer) {
    out_buffer_list_type res;
    
    for (int indexIn=0; indexIn< IN_BUFFER_LEN; indexIn++) {
      memory[indexOut] = buffer[indexIn];
      indexOut++;
      if (indexOut == OUT_BUFFER_LEN) {
        res.push_back(memory);
        indexOut = 0;
      };
    }
    return res;
  }

private:
  int indexOut;
  out_buffer_type memory;
};

#endif