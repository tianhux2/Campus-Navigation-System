<template>
  <!-- Welcome Screen View -->
  <div v-show="window === '1'" style="width: 100%; height: 100%; background: linear-gradient(180deg, #11ff77, #33ff33, #00ffff, #00ffff);">
    <img :src="getImageUrl('1.png')" style="position: fixed; top: 2.4%; left: 6.3%; width: 59.7%;">
    <img :src="getImageUrl('2.png')" style="position: fixed; top: 15%; left: 4.9%; width: 62.6%;">
    <img :src="getImageUrl('4.png')" style="position: fixed; bottom: 0%; left: 0%; width: 100%;">
    <p style="font-size: 6vh; font-family: xk; position: fixed; top: 9%; right: 8%; text-align: center;">C<br>A<br>M<br>P<br>U<br>S<br><br>N<br>A<br>V</p>
    <Transition name="slide-fade">
      <img v-if="show" :src="getImageUrl('3.png')" style="position: fixed; bottom: 9%; height: 29.5%; left: 0%;">
    </Transition>
    <button @click="move()" style="width: 100%; height: 100%; opacity: 0;"></button>
  </div>

  <!-- Desktop Map View -->
  <div v-show="window === '3'" :style="{'width':'100%','height':'100%','background-color':ccolor}">
    <a-layout style="width: 100%; height: 100%;">
      <a-layout-sider id="als1" width="300" style="background: #A5A6BB;">
        <a-layout-content id="alc1">
          <div style="top: 0px; width: 100%; height:10%; display: flex; flex-direction: row; justify-content: center;">
            <div style="height: 100%; margin-top: 10px;">
              <img :src="getImageUrl('logo2.png')" style="height: 100%;">
            </div>
          </div>
          <a-input-search v-model:value="search_target" placeholder="Enter classroom number" @search="search()" style="margin-top: 10px;"/>
          <div style="margin-top: 5px; text-align: center;">
            <a-button :type="now_point === 'starting' ? 'primary' : ''" style="color: white" @click="choose_point('starting')">{{starting_point}}</a-button>
            to
            <a-button :type="now_point === 'target' ? 'primary' : ''" style="color: white" @click="choose_point('target')">{{target_point}}</a-button>
            <a-button @click="query()">Query</a-button>
            <a-button @click="select_room()">Select</a-button>
          </div>
          <a-button-group style="width: 100%; margin-top: 2px;">
            <a-button v-for="item in floor" :key="item" :type="now_floor === item ? 'primary' : ''" @click="change_floor(item)" style="width: 20%; height: 100%;">{{item}}</a-button>
          </a-button-group>
        </a-layout-content>
        <a-layout-content id="alc2" :style="{'overflow-y': 'auto', 'height': alc2_height}">
          <v-md-preview :text="text" style="padding: 5px;"></v-md-preview>
        </a-layout-content>
      </a-layout-sider>
      <a-layout>
        <div style="width: 100%; height: 100%;">
          <div id="map" style="width: 100%; height: 100%;"></div>
        </div>
      </a-layout>
    </a-layout>
  </div>

  <!-- Mobile Map View -->
  <div v-show="window === '4'" :style="{'width':'100%','height':'100%','background-color':ccolor}">
    <div style="width: 100%; height: 100%;">
      <div id="map2" style="width: 100%; height: 100%;"></div>
    </div>
    <div style="position: fixed; bottom: 0px; width: 100%; height: 5%; text-align: center;">
      <a-button-group style="width: 80%; height: 100%;">
        <a-button v-for="item in floor" :key="item" :type="now_floor === item ? 'primary' : ''" @click="change_floor(item)" style="width: 20%; height: 100%;">{{item}}</a-button>
      </a-button-group>
    </div>
    <div>
      <a-button style="position: fixed; right: 0px; bottom: 20%; width: 8%; padding-left: 8px; padding-right: 20px; height: 15%;" @click="open = !open">V<br/>i<br/>e<br/>w<br/><br/>I<br/>n<br/>f<br/>o</a-button>
    </div>
    <div style="position: fixed; top: 0px; width: 100%; height:10%; display: flex; flex-direction: row; justify-content: center; padding-bottom: 10px; background: #A5A6BB;">
      <div style="height: 100%; margin-top: 10px;">
        <img :src="getImageUrl('logo.png')" style="height: 100%;">
      </div>
      <div style="height: 100%; width: 70vw;">
        <div style="height: 46%; width: 70vw; margin-top:3%; align-items: center;">
          <a-input-search v-model:value="search_target" placeholder="Enter classroom number" @search="search()" style="width: 50vw;"/>
          <a-button @click="select_room()" style="width: 20vw;">Select</a-button>
        </div>
        <div style="height: 46%; width: 70vw; margin-top:2%;">
          <a-button :type="now_point === 'starting' ? 'primary' : ''" style="width: 21vw; overflow: hidden; color: white" @click="choose_point('starting')">{{starting_point}}</a-button>
          to
          <a-button :type="now_point === 'target' ? 'primary' : ''" style="width: 21vw; overflow: hidden; color: white" @click="choose_point('target')">{{target_point}}</a-button>
          <a-button @click="query()" style="width: 20vw;">Query</a-button>
        </div>
      </div>
    </div>
    <a-drawer v-model:open="open" title="Location Details" placement="right" width="98%">
      <v-md-preview :text="text" style="padding: 5px; bottom: 0px; overflow-y: auto;"></v-md-preview>
    </a-drawer>
  </div>
</template>

<style>
  .slide-fade-enter-active {
    transition: all 3s ease-out;
  }
  .slide-fade-enter-from,
  .slide-fade-leave-to {
    transform: translateX(100vw);
    opacity: 0;
  }
</style>

<script>
  import { Map, View } from "ol";
  import { Vector as VectorLayer } from "ol/layer";
  import { Vector as VectorSource } from "ol/source";
  import { Fill, Stroke, Style, Text } from 'ol/style';
  import { defaults as defaultControls } from 'ol/control';
  import GeoJSON from "ol/format/GeoJSON";
  import axios from 'axios';

  // Helper function to convert Hex color to RGBA string
  var colorRgba = function(sHex, alpha) {
    var reg = /^#([0-9a-fA-f]{3}|[0-9a-fA-f]{6})$/;
    let sColor = sHex.toLowerCase();
    if (sColor && reg.test(sColor)) {
      if (sColor.length === 4) {
        var sColorNew = '#';
        for (let i = 1; i < 4; i += 1) {
          sColorNew += sColor.slice(i, i + 1).concat(sColor.slice(i, i + 1));
        }
        sColor = sColorNew;
      }
      var sColorChange = [];
      for (let i = 1; i < 7; i += 2) {
        sColorChange.push(parseInt('0x' + sColor.slice(i, i + 2)));
      }
      return 'rgba(' + sColorChange.join(',') + ',' + alpha + ')';
    } else {
      return sColor;
    }
  };

  // OpenLayers Map Feature styling callback function
  var styleFunction = function(feature) {
    let style = {
      "stroke": "#000000",
      "stroke-width": 1,
      "stroke-opacity": 1,
      "fill": "#ff00ff",
      "fill-opacity": 0.5,
      "name": ""
    };
    if (feature.get('stroke-width') !== undefined)
      style["stroke-width"] = feature.get('stroke-width');
    if (feature.get('stroke') !== undefined)
      style["stroke"] = feature.get('stroke');
    if (feature.get('fill') !== undefined)
      style["fill"] = feature.get('fill');
    if (feature.get('name') !== undefined)
      style["name"] = feature.get('name');
      
    return new Style({
      stroke: new Stroke({
        color: style['stroke'],
        width: style['stroke-width'],
        opacity: 1,
      }),
      fill: new Fill({
        color: colorRgba(style['fill'], style['fill-opacity']),
      }),
      text: new Text({
        text: style['name'],
        font: '15px bold serif',
        fill: new Fill({
          color: '#000'
        }),
      })
    });
  };

  var starting_point_feature;
  var target_point_feature;
  var now_point_feature = '';
  var map_source;
  var starting_point_id = -1;
  var target_point_id = -1;
  var search_array = [];
  var query_layer;

  export default {
    created() {
      let flag = (document.body.offsetHeight / document.body.offsetWidth) > 1.5;
      if (!flag) {
        this.window = '3';
        this.device = 'pc';
      } else {
        this.timer2 = setInterval(() => {
          clearInterval(this.timer2);
          this.move();
        }, 5000);
      }
    },
    data() {
      return {
        window: "1",
        count: 0,
        color: "red",
        ccolor: "white",
        now_floor: 'G',
        now_point: 'starting',
        starting_point: 'Not Selected',
        target_point: 'Not Selected',
        search_target: "",
        floor: ['G', '1', '2', '3', '4', '5'],
        backend_url: "/api/",
        show: false,
        device: 'phone',
        inf_state: true,
        open: false,
        alc2_height: "0px",
        text: 'Select a room on the map to view information.'
      };
    },
    methods: {
      move() {
        if (this.show === false) {
          this.show = true;
          this.timer = setInterval(() => {
            clearInterval(this.timer);
            this.window = '4';
          }, 3000);
        }
      },
      create_map(url = this.backend_url + "G.json") {
        map_source = new VectorSource({
          url: url,
          format: new GeoJSON(),
        });
        var layers = [
          new VectorLayer({
            source: map_source,
            style: styleFunction,
          }),
        ];
        this.now_point = 'starting';
        starting_point_id = -1;
        target_point_id = -1;
        this.starting_point = 'Not Selected';
        this.target_point = 'Not Selected';
        this.map.setView(new View({
          projection: "EPSG:4326",
          zoom: 5,
          center: [-36, 30],
        }));
        this.map.setLayers(layers);
        this.map.on('singleclick', this.mapClick);
      },
      mapClick(e) {
        this.clear_search();
        var feature = this.map.getFeaturesAtPixel(e.pixel, { hitTolerance: 1 })[0];
        if (!feature || feature.get('name') === undefined) {
          return;
        }
        if (now_point_feature !== '' && now_point_feature !== feature) {
          if (now_point_feature === starting_point_feature) {
            let style = styleFunction(now_point_feature);
            style.getFill().setColor('rgba(0, 0, 255, 0.5)');
            now_point_feature.setStyle(style);
          } else if (now_point_feature === target_point_feature) {
            let style = styleFunction(now_point_feature);
            style.getFill().setColor('rgba(0, 255, 0, 0.5)');
            now_point_feature.setStyle(style);
          } else {
            now_point_feature.setStyle(styleFunction(now_point_feature));
          }
        }
        now_point_feature = feature;
        let style = styleFunction(feature);
        style.getFill().setColor('rgba(0, 255, 255, 0.5)');
        feature.setStyle(style);
        this.text = "Loading...";
        var that = this;
        axios.post(this.backend_url + "text/" + feature.get('name'))
        .then(function(res) {
          that.text = res["data"];
        })
        .catch(function() {
          that.text = "Failed to load location details";
        });
      },
      select_room() {
        if (now_point_feature === '') {
          return;
        }
        let style = styleFunction(now_point_feature);
        if (this.now_point === "starting") {
          if (this.starting_point !== "Not Selected") {
            starting_point_feature.setStyle(styleFunction(starting_point_feature));
          }
          starting_point_feature = now_point_feature;
          style.getFill().setColor('rgba(0, 0, 255, 0.5)');
          now_point_feature.setStyle(style);
          this.starting_point = now_point_feature.get('name');
          starting_point_id = now_point_feature.get('ID');
          this.now_point = "target";
        } else if (this.now_point === "target") {
          if (this.target_point !== "Not Selected") {
            target_point_feature.setStyle(styleFunction(target_point_feature));
          }
          target_point_feature = now_point_feature;
          style.getFill().setColor('rgba(0, 255, 0, 0.5)');
          now_point_feature.setStyle(style);
          this.target_point = now_point_feature.get('name');
          target_point_id = now_point_feature.get('ID');
        }
      },
      change_floor(floor) {
        this.now_floor = floor;
        this.create_map(this.backend_url + floor + ".json");
      },
      choose_point(point) {
        this.now_point = point;
      },
      query() {
        this.map.removeLayer(query_layer);
        if (starting_point_id === -1 || target_point_id === -1) {
          alert("Please select both starting and target locations.");
          return;
        }
        var map = this.map;
        axios.post(this.backend_url + "query", "starting_point=" + starting_point_id + "&target_point=" + target_point_id)
        .then(function(res) {
          let map_line = new VectorSource({
            features: new GeoJSON().readFeatures(res["data"]),
          });
          query_layer.setSource(map_line);
          map.addLayer(query_layer);
        })
        .catch(function() {
          alert("Navigation path query failed.");
        });
      },
      search() {
        this.clear_search();
        var search_target = this.search_target.toUpperCase();
        map_source.forEachFeature(function(feature) {
          if (feature.get('name') === undefined) return;
          if (feature.get('name').indexOf(search_target) !== -1) {
            if ((feature.get('ID') !== starting_point_id) && (feature.get('ID') !== target_point_id)) {
              search_array.push(feature);
              let style = styleFunction(feature);
              style.getFill().setColor('rgba(255, 0, 0, 0.5)');
              feature.setStyle(style);
            }
          }
        });
        if (search_array.length === 1) {
          if (now_point_feature !== '' && now_point_feature !== search_array[0]) {
            if (now_point_feature === starting_point_feature) {
              let style = styleFunction(now_point_feature);
              style.getFill().setColor('rgba(0, 0, 255, 0.5)');
              now_point_feature.setStyle(style);
            } else if (now_point_feature === target_point_feature) {
              let style = styleFunction(now_point_feature);
              style.getFill().setColor('rgba(0, 255, 0, 0.5)');
              now_point_feature.setStyle(style);
            } else {
              now_point_feature.setStyle(styleFunction(now_point_feature));
            }
          }
          now_point_feature = search_array[0];
          this.text = "Loading...";
          var that = this;
          axios.post(this.backend_url + "text/" + now_point_feature.get('name'))
          .then(function(res) {
            that.text = res["data"];
          })
          .catch(function() {
            that.text = "Failed to load location details";
          });
        }
      },
      clear_search() {
        for (let feature in search_array) {
          if ((search_array[feature].get('ID') !== starting_point_id) && (search_array[feature].get('ID') !== target_point_id)) {
            let style = styleFunction(search_array[feature]);
            search_array[feature].setStyle(style);
          }
        }
        search_array = [];
      },
      getImageUrl(name) {
        return new URL(`./assets/${name}`, import.meta.url).href;
      }
    },
    mounted() {
      var that = this;
      let map1 = new Map({
        target: "map",
        controls: defaultControls({
          zoom: false,
          rotate: false,
          attribution: false,
        }),
      });
      let map2 = new Map({
        target: "map2",
        controls: defaultControls({
          zoom: false,
          rotate: false,
          attribution: false,
        }),
      });
      window.onload = function() {
        that.alc2_height = (document.getElementById("als1").offsetHeight - document.getElementById("alc1").offsetHeight) + "px";
      };
      window.onresize = function() {
        that.alc2_height = (document.getElementById("als1").offsetHeight - document.getElementById("alc1").offsetHeight) + "px";
        let flag = (document.body.offsetHeight / document.body.offsetWidth) > 1.5;
        let change = false;
        if (!flag) {
          that.window = '3';
          if (that.device === 'phone') change = true;
          that.device = 'pc';
        } else {
          that.window = '4';
          if (that.device === 'pc') change = true;
          that.device = 'phone';
        }
        if (change) {
          if (that.device === "pc") {
            that.map = map1;
          } else {
            that.map = map2;
          }
          that.create_map();
        }
        if (that.alc2_height === "0px") {
          that.$nextTick(function() {
            that.alc2_height = (document.getElementById("als1").offsetHeight - document.getElementById("alc1").offsetHeight) + "px";
          });
        }
      };
      if (this.device === "pc") {
        this.map = map1;
      } else {
        this.map = map2;
      }
      query_layer = new VectorLayer({
        style: styleFunction,
      });
      this.create_map();
    },
  };
</script>
