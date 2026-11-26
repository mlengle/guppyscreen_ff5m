// Settings > System: сеть и версия GuppyScreen (внизу правой колонки).

#include "doctest/doctest.h"

#include "app.h"
#include "fake_moonraker.h"
#include "ui.h"

#include "guppyscreen.h"

#include <mutex>
#include <string>

TEST_CASE("System shows GuppyScreen Version at the bottom of its column and the version on the next line") {
  FakeMoonraker moonraker(app::fixture("ad5m_basic.json"));
  app::start(moonraker);
  app::wait_ready(moonraker);
  ui::tap_tab(Nav::SETTINGS);
  ui::tap_label("System");
  lv_obj_t *label = ui::find_label("GuppyScreen Version", ui::Match::Contains);
  REQUIRE_MESSAGE(label != nullptr, ui::dump_screen());
  std::lock_guard<std::mutex> lock(GuppyScreen::get()->get_lock());
  const std::string text = lv_label_get_text(label);
  const std::string head = "GuppyScreen Version\n\t";
  REQUIRE_MESSAGE(text.rfind(head, 0) == 0, text);
  const std::string version = text.substr(head.size());
  CHECK(!version.empty());
  CHECK(version.find('\n') == std::string::npos);  // версия — последняя строка
  // Последний в колонке и прижат к её низу.
  lv_obj_t *col = lv_obj_get_parent(label);
  CHECK(lv_obj_get_index(label) == (int32_t)lv_obj_get_child_cnt(col) - 1);
  lv_area_t c, l;
  lv_obj_get_content_coords(col, &c);
  lv_obj_get_coords(label, &l);
  CHECK(l.y2 == c.y2);
}
