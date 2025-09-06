<script setup lang="ts">

import {states} from "@/saucer.ts";

async function NoAsync(){
  const result = await states.callCpp("test")
  alert(JSON.stringify(result))
}

async function Async(){
  const result = await states.callCpp("testAsync")
  alert(JSON.stringify(result))
}

</script>

<template>
  <div>
    <div style="height: 25px; background: #252525" data-webview-drag></div>
    <button @click="NoAsync">Test No Async</button>
    <button  @click="Async">Test Async</button>
  </div>
</template>

<style scoped>
button {
  display: block;
  width: 200px;
  font-family: Consolas, monospace;
  padding: 10px;
  font-weight: bold;
  font-size: 16px;
  border-radius: 5px;
}
</style>
