#pragma once

namespace setup_runner::registry {
    bool set_proxy_settings_per_user_to_1(); // [KEEP]

    // 追加: エクスプローラ表示設定（ユーザー設定） [ADD]
    bool set_hide_file_ext_to_0(); // [ADD]
    bool set_hidden_files_visible_to_1(); // [ADD]
}
