#ifndef _COMPONENT_HPP_
#define _COMPONENT_HPP_

class Component {

public:
  bool isActive();
  virtual void setActive(bool active);

private:
  bool m_is_active;
};

#endif
