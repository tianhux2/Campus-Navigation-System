import { createApp } from 'vue'
import App from './App.vue'

import Antd from 'ant-design-vue';
import VMdPreview from '@kangc/v-md-editor/lib/preview';
import '@kangc/v-md-editor/lib/style/preview.css';
import githubTheme from '@kangc/v-md-editor/lib/theme/github.js';
import '@kangc/v-md-editor/lib/theme/style/github.css';
import createEmojiPlugin from '@kangc/v-md-editor/lib/plugins/emoji/index';
import '@kangc/v-md-editor/lib/plugins/emoji/emoji.css';

import hljs from 'highlight.js';

import "./assets/font/font.css";

VMdPreview.use(githubTheme, {
  Hljs: hljs,
});
VMdPreview.use(createEmojiPlugin());

createApp(App).use(VMdPreview).use(Antd).mount('#app')