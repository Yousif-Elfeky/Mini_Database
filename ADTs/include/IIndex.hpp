#pragma once
#include <string>
enum class IndexType { Hash, AVL };
class IIndex {
 public:
  virtual ~IIndex() = default;
  virtual const std::string& getField() const { return m_field; }
  virtual void setField(const std::string& field) { m_field = field; }
  virtual IndexType getType() const = 0;

 protected:
  std::string m_field;
};